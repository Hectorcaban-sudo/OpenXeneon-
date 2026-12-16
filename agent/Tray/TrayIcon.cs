using System;
using System.Windows.Forms;
using OpenXeneon.Agent.Serial;

namespace OpenXeneon.Agent.Tray;

public class TrayIcon : IDisposable
{
    private readonly NotifyIcon _notifyIcon;
    private readonly SerialHost _serialHost;

    public TrayIcon(SerialHost serialHost)
    {
        _serialHost = serialHost;

        _notifyIcon = new NotifyIcon
        {
            Text = "OpenXeneon Agent",
            Icon = SystemIcons.Application,   // replace with proper icon later
            Visible = true
        };

        var menu = new ContextMenuStrip();
        menu.Items.Add("Status: Starting...", null, null);
        menu.Items.Add(new ToolStripSeparator());
        menu.Items.Add("Exit", null, OnExit);

        _notifyIcon.ContextMenuStrip = menu;

        _serialHost.ConnectionChanged += connected =>
        {
            UpdateStatus(connected);
        };

        UpdateStatus(false);
    }

    private void UpdateStatus(bool connected)
    {
        var status = connected
            ? $"Connected ({_serialHost.PortName})"
            : "Disconnected";

        if (_notifyIcon.ContextMenuStrip?.Items.Count > 0)
        {
            _notifyIcon.ContextMenuStrip.Items[0].Text = $"Status: {status}";
        }

        _notifyIcon.Text = $"OpenXeneon Agent - {status}";
    }

    private void OnExit(object? sender, EventArgs e)
    {
        _serialHost.Stop();
        _notifyIcon.Visible = false;
        Application.Exit();
    }

    public void Dispose()
    {
        _notifyIcon.Dispose();
    }
}
