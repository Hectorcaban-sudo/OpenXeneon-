using System;
using Newtonsoft.Json.Linq;

namespace OpenXeneon.Agent.Actions;

public class ActionExecutor
{
    public void Execute(JObject action)
    {
        var type = action.Value<string>("type")?.ToLowerInvariant();

        switch (type)
        {
            case "key":
                HandleKey(action);
                break;

            case "command":
                HandleCommand(action);
                break;

            case "obs":
                HandleObs(action);
                break;

            default:
                Console.WriteLine($"[ActionExecutor] Unknown action type: {type}");
                break;
        }
    }

    private void HandleKey(JObject action)
    {
        var keys = action["keys"] as JArray;
        if (keys == null || keys.Count == 0)
        {
            Console.WriteLine("[ActionExecutor] key action missing keys");
            return;
        }

        // TODO: real SendInput implementation
        // For now just log what we would send
        var keyList = string.Join("+", keys.Select(k => k.ToString()));
        Console.WriteLine($"[ActionExecutor] KEY: {keyList}");

        // Example future mapping:
        // volume_up, volume_down, volume_mute, media_play_pause, media_next, media_prev
        // or generic keys like "ctrl", "c", etc.
    }

    private void HandleCommand(JObject action)
    {
        var command = action.Value<string>("command");
        Console.WriteLine($"[ActionExecutor] COMMAND: {command}");

        switch (command)
        {
            case "open_start_menu":
                // TODO: simulate Win key
                break;

            default:
                Console.WriteLine($"[ActionExecutor] Unhandled command: {command}");
                break;
        }
    }

    private void HandleObs(JObject action)
    {
        var scene = action.Value<string>("scene");
        var source = action.Value<string>("source");

        Console.WriteLine($"[ActionExecutor] OBS scene={scene}, source={source}");

        // TODO: connect to OBS WebSocket and switch scene
    }
}
