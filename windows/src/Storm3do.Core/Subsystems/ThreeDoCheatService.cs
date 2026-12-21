// Copyright (c) 2026 STORM TEAM. All rights reserved.
// Licensed under the Mozilla Public License, Version 2.0 (MPL-2.0).

using System.Text.Json;
using Storm3do.Core.Configuration;
using Storm3do.Core.Localization;
using Storm3do.Core.Native;
using Storm3do.Core.Paths;

namespace Storm3do.Core.Subsystems;

/// <summary>
/// Manages per-ROM GameShark, ActionReplay, and GameGenie cheats and pushes them into storm_3do_core.dll.
/// </summary>
public sealed class ThreeDoCheatService
{
    private readonly List<ThreeDoCheatEntry> _cheats = [];
    private readonly object _lock = new();

    public IReadOnlyList<ThreeDoCheatEntry> Cheats
    {
        get
        {
            lock (_lock) return _cheats.ToList();
        }
    }

    public void LoadCheatsForRom(string romKey)
    {
        if (string.IsNullOrWhiteSpace(romKey)) return;
        string path = Storm3doPaths.GetCheatsFilePath(romKey);
        lock (_lock)
        {
            _cheats.Clear();
            if (File.Exists(path))
            {
                try
                {
                    string json = File.ReadAllText(path);
                    var items = JsonSerializer.Deserialize(json, ThreeDoJsonContext.Default.ListThreeDoCheatEntry);
                    if (items != null) _cheats.AddRange(items);
                }
                catch
                {
                }
            }
        }
    }

    public void SaveCheatsForRom(string romKey)
    {
        if (string.IsNullOrWhiteSpace(romKey)) return;
        try
        {
            Directory.CreateDirectory(Storm3doPaths.CheatsDirectory);
            string path = Storm3doPaths.GetCheatsFilePath(romKey);
            lock (_lock)
            {
                string json = JsonSerializer.Serialize(_cheats, ThreeDoJsonContext.Default.ListThreeDoCheatEntry);
                File.WriteAllText(path, json);
            }
        }
        catch
        {
        }
    }

    public void AddCheat(ThreeDoCheatEntry entry, string romKey)
    {
        lock (_lock) _cheats.Add(entry);
        SaveCheatsForRom(romKey);
    }

    public void ToggleCheat(int index, string romKey)
    {
        lock (_lock)
        {
            if (index >= 0 && index < _cheats.Count)
            {
                _cheats[index].Enabled = !_cheats[index].Enabled;
            }
        }
        SaveCheatsForRom(romKey);
    }

    public void RemoveCheat(int index, string romKey)
    {
        lock (_lock)
        {
            if (index >= 0 && index < _cheats.Count)
            {
                _cheats.RemoveAt(index);
            }
        }
        SaveCheatsForRom(romKey);
    }

    public void ApplyToNative(nint nativeCtx, bool cheatsAllowed = true)
    {
        if (nativeCtx == nint.Zero || !NativeCoreBindings.IsAvailable) return;

        NativeCoreBindings.storm_3do_cheats_clear(nativeCtx);
        if (!cheatsAllowed) return;

        List<ThreeDoCheatEntry> snapshot;
        lock (_lock) snapshot = _cheats.Where(c => c.Enabled).ToList();

        foreach (var cheat in snapshot)
        {
            if (!string.IsNullOrWhiteSpace(cheat.Code))
            {
                NativeCoreBindings.storm_3do_cheat_add(
                    nativeCtx,
                    string.IsNullOrWhiteSpace(cheat.Name) ? ThreeDoLoc.T("CheatDefaultName") : cheat.Name,
                    cheat.Code,
                    1);
            }
        }
    }
}
