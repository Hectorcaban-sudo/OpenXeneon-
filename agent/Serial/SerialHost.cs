using System;
using System.IO.Ports;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using Newtonsoft.Json.Linq;
using OpenXeneon.Agent.Actions;

namespace OpenXeneon.Agent.Serial;

public class SerialHost
{
    private readonly ActionExecutor _actionExecutor;
    private SerialPort? _port;
    private CancellationTokenSource? _cts;
    private readonly object _lock = new();

    public bool IsConnected => _port?.IsOpen ?? false;
    public string? PortName => _port?.PortName;

    public event Action<bool>? ConnectionChanged;

    public SerialHost(ActionExecutor actionExecutor)
    {
        _actionExecutor = actionExecutor;
    }

    public void Start()
    {
        _cts = new CancellationTokenSource();
        Task.Run(() => WatchLoop(_cts.Token));
    }

    public void Stop()
    {
        _cts?.Cancel();
        ClosePort();
    }

    private async Task WatchLoop(CancellationToken ct)
    {
        while (!ct.IsCancellationRequested)
        {
            try
            {
                if (!IsConnected)
                {
                    TryConnect();
                }

                await Task.Delay(2000, ct);
            }
            catch (TaskCanceledException) { break; }
            catch (Exception ex)
            {
                Console.WriteLine($"[SerialHost] Watch error: {ex.Message}");
                await Task.Delay(3000, ct);
            }
        }
    }

    private void TryConnect()
    {
        // Simple strategy: try all COM ports and look for a handshake later.
        // For now we just open the first available port that looks usable.
        // TODO: improve with VID/PID or a proper hello handshake.

        foreach (var name in SerialPort.GetPortNames())
        {
            try
            {
                var port = new SerialPort(name, 115200)
                {
                    Encoding = Encoding.UTF8,
                    NewLine = "\n",
                    ReadTimeout = 500,
                    WriteTimeout = 500,
                    DtrEnable = true,
                    RtsEnable = true
                };

                port.Open();
                port.DataReceived += OnDataReceived;

                lock (_lock)
                {
                    _port = port;
                }

                Console.WriteLine($"[SerialHost] Connected to {name}");
                ConnectionChanged?.Invoke(true);

                // Optional: send hello
                SendJson(new JObject
                {
                    ["type"] = "hello",
                    ["role"] = "agent",
                    ["version"] = "0.1"
                });

                return;
            }
            catch
            {
                // try next port
            }
        }
    }

    private void OnDataReceived(object sender, SerialDataReceivedEventArgs e)
    {
        try
        {
            if (_port == null || !_port.IsOpen) return;

            string line;
            lock (_lock)
            {
                line = _port.ReadLine();
            }

            if (string.IsNullOrWhiteSpace(line)) return;

            HandleMessage(line.Trim());
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[SerialHost] Read error: {ex.Message}");
            ClosePort();
        }
    }

    private void HandleMessage(string line)
    {
        try
        {
            var msg = JObject.Parse(line);
            var type = msg.Value<string>("type");

            switch (type)
            {
                case "action":
                    var action = msg["action"] as JObject;
                    if (action != null)
                        _actionExecutor.Execute(action);
                    break;

                case "hello":
                    Console.WriteLine($"[SerialHost] Device hello: {msg}");
                    break;

                default:
                    Console.WriteLine($"[SerialHost] Unknown message type: {type}");
                    break;
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[SerialHost] Parse error: {ex.Message} | line={line}");
        }
    }

    public void SendJson(JObject obj)
    {
        try
        {
            if (_port == null || !_port.IsOpen) return;

            var line = obj.ToString(Newtonsoft.Json.Formatting.None) + "\n";
            lock (_lock)
            {
                _port.Write(line);
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[SerialHost] Write error: {ex.Message}");
            ClosePort();
        }
    }

    private void ClosePort()
    {
        lock (_lock)
        {
            if (_port != null)
            {
                try
                {
                    _port.DataReceived -= OnDataReceived;
                    if (_port.IsOpen) _port.Close();
                    _port.Dispose();
                }
                catch { }

                _port = null;
                ConnectionChanged?.Invoke(false);
                Console.WriteLine("[SerialHost] Disconnected");
            }
        }
    }
}
