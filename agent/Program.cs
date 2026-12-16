using System;
using System.Windows.Forms;
using OpenXeneon.Agent.Serial;
using OpenXeneon.Agent.Actions;
using OpenXeneon.Agent.Tray;

namespace OpenXeneon.Agent;

internal static class Program
{
    [STAThread]
    static void Main()
    {
        ApplicationConfiguration.Initialize();

        var actionExecutor = new ActionExecutor();
        var serialHost = new SerialHost(actionExecutor);
        var tray = new TrayIcon(serialHost);

        // Start listening for the device
        serialHost.Start();

        Application.Run();
    }
}
