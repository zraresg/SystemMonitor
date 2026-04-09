using System.ComponentModel.DataAnnotations;

namespace DotnetApi.Models;

public class SystemMetric
{
    [Key]
    public int Id { get; set; }
    public DateTime Timestamp { get; set; } = DateTime.UtcNow;
    public float CpuUsage { get; set; }
    public float MemoryUsage { get; set; }
}
