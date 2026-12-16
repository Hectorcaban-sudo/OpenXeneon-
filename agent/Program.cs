using System;
using System.Windows.Forms;
using OpenXeneon.Agent.Serial;
using OpenXeneon.Agent.Actions;
using OpenXeneon.Agent.Tray;
using OpenXeneon.Agent.Sensors;

namespace OpenXeneon.Agent;

internal static class Program
{
    [STAThread]
    static void Main()
    {
        ApplicationConfiguration.Initialize();

        var actionExecutor = new ActionExecutor();
        var serialHost = new SerialHost(actionExecutor);
        using var sensorCollector = new SensorCollector(serialHost);
        var tray = new TrayIcon(serialHost);

        // Start serial + sensors
        serialHost.Start();
        sensorCollector.Start();

        Application.Run();

        // Cleanup
        sensorCollector.Stop();
        serialHost.Stop();
    }
}
