using Microsoft.EntityFrameworkCore;
using DotnetApi.Models;

namespace DotnetApi.Data;

public class AppDbContext : DbContext
{
    public AppDbContext(DbContextOptions<AppDbContext> options) : base(options) { }

    public DbSet<SystemMetric> SystemMetrics { get; set; }

    protected override void OnModelCreating(ModelBuilder modelBuilder)
    {
        modelBuilder.Entity<SystemMetric>().ToTable("systemmetrics");
        modelBuilder.Entity<SystemMetric>().Property(e => e.Id).HasColumnName("id");
        modelBuilder.Entity<SystemMetric>().Property(e => e.Timestamp).HasColumnName("timestamp");
        modelBuilder.Entity<SystemMetric>().Property(e => e.CpuUsage).HasColumnName("cpuusage");
        modelBuilder.Entity<SystemMetric>().Property(e => e.MemoryUsage).HasColumnName("memoryusage");
    }
}
