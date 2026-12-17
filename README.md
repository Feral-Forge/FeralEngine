# Feral Engine

<p align="center">
  <img src="misc/logo/logo_outlined.svg" width="400" alt="Feral Engine logo">
</p>

## A specialized 2D and 3D game engine

**Feral Engine is a private, branded Godot 4.8 source distribution created for Feral Forge games.**
It keeps Godot's cross-platform editor and runtime, with a Feral look, a Feral editor theme,
built-in Steam support and optional Discord Rich Presence.

One source tree builds two editions:

| Edition | Editor executable | Use it for |
| --- | --- | --- |
| Feral Engine | `feral.windows.editor.x86_64.exe` | GDScript projects |
| Feral Engine C# | `feral.windows.editor.x86_64.mono.exe` + `GodotSharp/` | C# (.NET) projects |

Either edition can also be built with Discord presence (adds `.discord` to the file names).

Feral Engine includes:

- Feral application, editor, project, document and platform artwork.
- A dark default editor theme with a `#da2e2e` accent and `#1a1a1a` base.
- GodotSteam 4.22.1 compiled in (`Steam`, `SteamMultiplayerPeer`, `SteamPacketPeer`).
- The `DiscordPresence` singleton (Windows x64, see `modules/discord_presence/README.md`).
- `feral` executable names and `official` build metadata.

![Screenshot of a game project in the Feral Engine editor](docs/feral-editor-preview.png)

## Building on Windows

Run these from a **Developer PowerShell for Visual Studio** in this folder.
Everything lands in `bin/`. Add `-j8` (or your core count) to any `scons` line.

### Feral Engine (GDScript)

```powershell
scons platform=windows arch=x86_64 d3d12=no angle=no accesskit=no module_godotsteam_enabled=yes target=editor
scons platform=windows arch=x86_64 d3d12=no angle=no accesskit=no module_godotsteam_enabled=yes target=template_release
```

### Feral Engine C#

Needs the .NET SDK 8 or newer. Three steps: build with C#, generate the C# glue, build the .NET assemblies.

```powershell
scons platform=windows arch=x86_64 d3d12=no angle=no accesskit=no module_godotsteam_enabled=yes module_mono_enabled=yes target=editor
bin\feral.windows.editor.x86_64.mono.exe --headless --generate-mono-glue modules/mono/glue
python modules/mono/build_scripts/build_assemblies.py --godot-output-dir=./bin --godot-platform=windows --push-nupkgs-local C:\FeralNuGet
scons platform=windows arch=x86_64 d3d12=no angle=no accesskit=no module_godotsteam_enabled=yes module_mono_enabled=yes target=template_release
```

`--push-nupkgs-local` puts the Feral `Godot.NET.Sdk` packages in `C:\FeralNuGet`. Add that folder as a
NuGet source so C# games compile against Feral's API, including the `Steam` and `DiscordPresence` classes:

```powershell
dotnet nuget add source C:\FeralNuGet --name FeralNuGet
```

### Discord builds

Add these to any build line above:

```
module_discord_presence_enabled=yes extra_suffix=discord
```

Template builds also add `disable_path_overrides=yes`. Ship `discord_partner_sdk.dll` (and the SDK's
`License-Notices.txt`) next to the executable.

## SDKs (not in git)

Valve and Discord do not allow their SDKs to be redistributed. They live in ignored folders:

- Steamworks SDK: merge its `sdk` folder into `modules/godotsteam/sdk/`
  (needs `public/steam/steam_api.h` and `redistributable_bin/win64/steam_api64.lib` + `.dll`).
- Discord Social SDK 1.10.19337: see `modules/discord_presence/README.md`.

Without an SDK, that module switches itself off and the engine still builds.

## Updating to a newer Godot

This repository keeps Godot's history, with Godot's repository as the `upstream` remote.

```powershell
git fetch upstream tag 4.8.1-stable
git merge 4.8.1-stable
```

Fix any conflicts, set the new version in `version.py`, and rebuild.
`FERAL_REBRAND.md` lists every file the rebrand touches.

## Licensing and origin

Feral Engine is based on Godot Engine 4.8 and remains subject to Godot's MIT license. GodotSteam is
included under its MIT license. Required copyright, author and third-party notices are kept in this
repository.

This repository is an independent rebrand and is not affiliated with or endorsed by the Godot Engine
project or the Godot Foundation.
