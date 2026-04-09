#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include "httplib.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

struct CpuStats {
    long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
};

std::string get_proc_path() {
    const char* val = std::getenv("PROC_PATH");
    return val == nullptr ? "/proc" : std::string(val);
}

CpuStats read_cpu_stats() {
    std::string path = get_proc_path() + "/stat";
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open " << path << ". Check volume mapping!" << std::endl;
        return {0};
    }
    std::cout << "[INFO] Reading CPU data from: " << path << std::endl;
    std::string line;
    std::getline(file, line);
    std::string cpu;
    CpuStats stats = {0};
    std::stringstream ss(line);
    ss >> cpu >> stats.user >> stats.nice >> stats.system >> stats.idle >> stats.iowait >> stats.irq >> stats.softirq >> stats.steal >> stats.guest >> stats.guest_nice;
    return stats;
}

float calculate_cpu_usage(const CpuStats& prev, const CpuStats& curr) {
    long prev_idle = prev.idle + prev.iowait;
    long curr_idle = curr.idle + curr.iowait;
    long prev_non_idle = prev.user + prev.nice + prev.system + prev.irq + prev.softirq + prev.steal;
    long curr_non_idle = curr.user + curr.nice + curr.system + curr.irq + curr.softirq + curr.steal;

    long prev_total = prev_idle + prev_non_idle;
    long curr_total = curr_idle + curr_non_idle;
    long total_diff = curr_total - prev_total;
    long idle_diff = curr_idle - prev_idle;
    std::cout << "[DEBUG] CPU Total usage: " << total_diff << ", Idle: " << idle_diff << std::endl;
    if (total_diff <= 0) return 0.0f;
    return static_cast<float>(total_diff - idle_diff) / total_diff * 100.0f;
}

float read_memory_usage() {
    std::string path = get_proc_path() + "/meminfo";
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open " << path << std::endl;
        return 0.0f;
    }
    std::string line;
    long total = 0, available = -1, free = 0, buffers = 0, cached = 0;
    while (std::getline(file, line)) {
        if (line.find("MemTotal:") == 0) sscanf(line.c_str(), "MemTotal: %ld", &total);
        if (line.find("MemAvailable:") == 0) sscanf(line.c_str(), "MemAvailable: %ld", &available);
        if (line.find("MemFree:") == 0) sscanf(line.c_str(), "MemFree: %ld", &free);
        if (line.find("Buffers:") == 0) sscanf(line.c_str(), "Buffers: %ld", &buffers);
        if (line.find("Cached:") == 0) sscanf(line.c_str(), "Cached: %ld", &cached);
    }
    
    long used;
    if (available != -1) {
        used = total - available;
    } else {
        used = total - free - buffers - cached;
    }
    
    if (total == 0) return 0.0f;
    float percent = static_cast<float>(used) / total * 100.0f;
    std::cout << "[INFO] Reading memory data from: " << path << std::endl;
    std::cout << "[DEBUG] Host Total RAM: " << (total / 1024) << " MB, Used: " << (used / 1024) << " MB (" << percent << "%)" << std::endl;
    return percent;
}

int main() {
    std::cout << "Starting C++ Agent..." << std::endl;
    httplib::Client cli("http://dotnet-api:8080");

    CpuStats prev_stats = read_cpu_stats();
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        CpuStats curr_stats = read_cpu_stats();
        float cpu_usage = calculate_cpu_usage(prev_stats, curr_stats);
        prev_stats = curr_stats;

        float mem_usage = read_memory_usage();

        json j;
        j["cpuUsage"] = cpu_usage;
        j["memoryUsage"] = mem_usage;

        auto res = cli.Post("/api/metrics", j.dump(), "application/json");
        if (res && res->status == 200) {
            std::cout << "Successfully sent metrics: CPU " << cpu_usage << "%, MEM " << mem_usage << "%" << std::endl;
        } else {
            std::cerr << "Failed to send metrics: " << (res ? std::to_string(res->status) : "Connection error") << std::endl;
        }
    }
    return 0;
}
