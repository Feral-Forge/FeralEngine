# Feral Engine rebrand map

Base: Godot `4.8-stable` (upstream remote `upstream`). When moving to a newer Godot, these are the
files to check after the merge.

## Applied branding

- Product metadata: `version.py` (`short_name = "feral"`, `name = "Feral Engine"`, empty `website`)
- Default theme: `editor/themes/editor_theme_manager.cpp` (accent `#da2e2e`, base `#1a1a1a`)
- Editor/project icons: `editor/icons/DefaultProjectIcon.svg`, `editor/icons/TitleBarLogo.svg`
- Application icon and splash: `main/app_icon.png`, `main/splash.png`
- Windows icons: `platform/windows/godot.ico` and `godot_console.ico`
- Distribution and document artwork: `misc/dist/` (incl. `icon_console.svg`) and `misc/logo/`
- `feral` filename prefix: `SConstruct` (`vsproj_name`), `methods.py`, `platform/*/SCsub`,
  `platform/web/emscripten_helpers.py`
- `official` build label: `methods.py`, `platform_methods.py`, `platform/android/java/app/config.gradle`
- Linux metadata text: `misc/dist/linux/godot.6`, `misc/dist/linux/org.godotengine.Godot.appdata.xml`
- Repository text: `README.md`, `DONORS.md`, this file
- Removed: `.github/` (Godot's CI and issue templates) and `.git-blame-ignore-revs`

## Integrated modules

- `modules/godotsteam/`: GodotSteam 4.22.1. Registers `Steam`, `SteamMultiplayerPeer` and
  `SteamPacketPeer`. Steamworks SDK goes in the ignored `sdk/` folder.
- `modules/discord_presence/`: Feral's own Discord Rich Presence module (Discord Social SDK
  1.10.19337, Windows x64). See its README.

The separately supplied MultiplayerPeer 4.16.2 source is kept under
`extras/godotsteam-multiplayerpeer-retired/` for reference only. It stays outside `modules/` because
that project is retired and compiling it with current GodotSteam would register duplicate classes.

## Upstream notices

Godot copyright headers, `LICENSE.txt`, `AUTHORS.md`, and third-party license material are deliberately
retained. They are legal attribution, not repository branding.

## Private-studio cleanup

- `editor/editor_node.cpp/.h`: the Help menu only keeps Search Help and Copy System Info (no docs,
  forum, community, bug report, feature, docs feedback, About or Support entries).
- `editor/project_manager/project_manager.cpp/.h`: no Donate button and no About dialog.
- `DONORS.md`: emptied.

Required copyright and license notices remain in the source distribution.
