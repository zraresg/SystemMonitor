using Microsoft.AspNetCore.Mvc;
using Microsoft.EntityFrameworkCore;
using DotnetApi.Data;
using DotnetApi.Models;

namespace DotnetApi.Controllers;

[ApiController]
[Route("api/[controller]")]
public class MetricsController : ControllerBase
{
    private readonly AppDbContext _context;

    public MetricsController(AppDbContext context)
    {
        _context = context;
    }

    [HttpPost]
    public async Task<IActionResult> PostMetric([FromBody] SystemMetric metric)
    {
        Console.WriteLine($"Received metrics: CPU {metric.CpuUsage}%, MEM {metric.MemoryUsage}%");
        metric.Timestamp = DateTime.UtcNow; // Ensure timestamp is set
        _context.SystemMetrics.Add(metric);
        await _context.SaveChangesAsync();
        return Ok();
    }

    [HttpGet]
    public async Task<ActionResult<IEnumerable<SystemMetric>>> GetMetrics([FromQuery] int limit = 20)
    {
        return await _context.SystemMetrics
            .OrderByDescending(m => m.Timestamp)
            .Take(limit)
            .Reverse()
            .ToListAsync();
    }
}
