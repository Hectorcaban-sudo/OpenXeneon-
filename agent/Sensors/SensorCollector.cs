using System;
using System.Diagnostics;
using System.Threading;
using System.Threading.Tasks;
using Newtonsoft.Json.Linq;
using OpenXeneon.Agent.Serial;

namespace OpenXeneon.Agent.Sensors;

/// <summary>
/// Collects basic system metrics and sends them to the device over USB.
/// 
/// Current implementation uses PerformanceCounter + a simple fallback.
/// Later we can swap in LibreHardwareMonitor for real CPU/GPU temperatures.
/// </summary>
public class SensorCollector
{
    private readonly SerialHost _serialHost;
    private CancellationTokenSource? _cts;

    private readonly PerformanceCounter? _cpuCounter;

    public int IntervalMs { get; set; } = 2000;

    public SensorCollector(SerialHost serialHost)
    {
        _serialHost = serialHost;

        try
        {
            _cpuCounter = new PerformanceCounter("Processor", "% Processor Time", "_Total");
            _cpuCounter.NextValue(); // first call is always 0
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[SensorCollector] Could not create CPU counter: {ex.Message}");
            _cpuCounter = null;
        }
    }

    public void Start()
    {
        _cts = new CancellationTokenSource();
        Task.Run(() => Loop(_cts.Token));
    }

    public void Stop()
    {
        _cts?.Cancel();
    }

    private async Task Loop(CancellationToken ct)
    {
        while (!ct.IsCancellationRequested)
        {
            try
            {
                if (_serialHost.IsConnected)
                {
                    var data = Collect();
                    _serialHost.SendJson(data);
                }

                await Task.Delay(IntervalMs, ct);
            }
            catch (TaskCanceledException)
            {
                break;
            }
            catch (Exception ex)
            {
                Console.WriteLine($"[SensorCollector] Error: {ex.Message}");
                await Task.Delay(3000, ct);
            }
        }
    }

    private JObject Collect()
    {
        float cpuUsage = 0;

        try
        {
            if (_cpuCounter != null)
            {
                cpuUsage = _cpuCounter.NextValue();
            }
        }
        catch { /* ignore */ }

        // Placeholder values until we integrate LibreHardwareMonitor
        // (real CPU/GPU temperatures need a proper hardware library)
        float cpuTemp = 0;
        float gpuTemp = 0;
        float gpuUsage = 0;

        var payload = new JObject
        {
            ["type"] = "sensors",
            ["cpu_usage"] = Math.Round(cpuUsage, 1),
            ["cpu_temp"] = cpuTemp,
            ["gpu_usage"] = gpuUsage,
            ["gpu_temp"] = gpuTemp,
            ["timestamp"] = DateTimeOffset.UtcNow.ToUnixTimeSeconds()
        };

        return payload;
    }
}
