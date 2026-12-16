using System;
using System.Threading;
using System.Threading.Tasks;
using LibreHardwareMonitor.Hardware;
using Newtonsoft.Json.Linq;
using OpenXeneon.Agent.Serial;

namespace OpenXeneon.Agent.Sensors;

/// <summary>
/// Collects system metrics using LibreHardwareMonitor and sends them to the device over USB.
/// Requires administrator privileges for full sensor access on many systems.
/// </summary>
public class SensorCollector : IDisposable
{
    private readonly SerialHost _serialHost;
    private CancellationTokenSource? _cts;
    private readonly Computer _computer;
    private readonly UpdateVisitor _visitor = new();

    public int IntervalMs { get; set; } = 2000;

    public SensorCollector(SerialHost serialHost)
    {
        _serialHost = serialHost;

        _computer = new Computer
        {
            IsCpuEnabled = true,
            IsGpuEnabled = true,
            IsMemoryEnabled = false,
            IsMotherboardEnabled = false,
            IsControllerEnabled = false,
            IsNetworkEnabled = false,
            IsStorageEnabled = false
        };

        try
        {
            _computer.Open();
            Console.WriteLine("[SensorCollector] LibreHardwareMonitor opened");
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[SensorCollector] Failed to open LHM: {ex.Message}");
            Console.WriteLine("[SensorCollector] Tip: run the agent as Administrator for full sensor access");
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
        float cpuTemp = 0;
        float cpuUsage = 0;
        float gpuTemp = 0;
        float gpuUsage = 0;

        try
        {
            _computer.Accept(_visitor);

            foreach (var hardware in _computer.Hardware)
            {
                hardware.Update();

                // CPU
                if (hardware.HardwareType == HardwareType.Cpu)
                {
                    foreach (var sensor in hardware.Sensors)
                    {
                        if (sensor.SensorType == SensorType.Temperature)
                        {
                            // Prefer "CPU Package" or "Core Average"
                            var name = sensor.Name ?? "";
                            if (name.Contains("Package", StringComparison.OrdinalIgnoreCase) ||
                                name.Contains("Average", StringComparison.OrdinalIgnoreCase) ||
                                name.Contains("Tctl", StringComparison.OrdinalIgnoreCase))
                            {
                                cpuTemp = sensor.Value ?? cpuTemp;
                            }
                            else if (cpuTemp <= 0 && sensor.Value.HasValue)
                            {
                                cpuTemp = sensor.Value.Value;
                            }
                        }
                        else if (sensor.SensorType == SensorType.Load)
                        {
                            var name = sensor.Name ?? "";
                            if (name.Contains("Total", StringComparison.OrdinalIgnoreCase) ||
                                name.Contains("CPU Total", StringComparison.OrdinalIgnoreCase))
                            {
                                cpuUsage = sensor.Value ?? cpuUsage;
                            }
                        }
                    }
                }

                // GPU (NVIDIA / AMD / Intel)
                if (hardware.HardwareType is HardwareType.GpuNvidia
                    or HardwareType.GpuAmd
                    or HardwareType.GpuIntel)
                {
                    foreach (var sensor in hardware.Sensors)
                    {
                        if (sensor.SensorType == SensorType.Temperature)
                        {
                            var name = sensor.Name ?? "";
                            if (name.Contains("Core", StringComparison.OrdinalIgnoreCase) ||
                                name.Contains("GPU", StringComparison.OrdinalIgnoreCase))
                            {
                                gpuTemp = sensor.Value ?? gpuTemp;
                            }
                            else if (gpuTemp <= 0 && sensor.Value.HasValue)
                            {
                                gpuTemp = sensor.Value.Value;
                            }
                        }
                        else if (sensor.SensorType == SensorType.Load)
                        {
                            var name = sensor.Name ?? "";
                            // Common names: "GPU Core", "D3D 3D", "Load"
                            if (name.Contains("Core", StringComparison.OrdinalIgnoreCase) ||
                                name.Contains("D3D", StringComparison.OrdinalIgnoreCase) ||
                                name.Contains("3D", StringComparison.OrdinalIgnoreCase) ||
                                name.Equals("Load", StringComparison.OrdinalIgnoreCase))
                            {
                                gpuUsage = sensor.Value ?? gpuUsage;
                            }
                        }
                    }
                }
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[SensorCollector] Collect error: {ex.Message}");
        }

        var payload = new JObject
        {
            ["type"] = "sensors",
            ["cpu_usage"] = Math.Round(cpuUsage, 1),
            ["cpu_temp"] = Math.Round(cpuTemp, 1),
            ["gpu_usage"] = Math.Round(gpuUsage, 1),
            ["gpu_temp"] = Math.Round(gpuTemp, 1),
            ["timestamp"] = DateTimeOffset.UtcNow.ToUnixTimeSeconds()
        };

        return payload;
    }

    public void Dispose()
    {
        try
        {
            _computer.Close();
        }
        catch { }
    }

    private class UpdateVisitor : IVisitor
    {
        public void VisitComputer(IComputer computer) => computer.Traverse(this);

        public void VisitHardware(IHardware hardware)
        {
            hardware.Update();
            foreach (var sub in hardware.SubHardware)
                sub.Accept(this);
        }

        public void VisitSensor(ISensor sensor) { }
        public void VisitParameter(IParameter parameter) { }
    }
}
