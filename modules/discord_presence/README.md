# Discord Rich Presence

Native Windows x64 Feral module using the official Discord Social SDK 1.10.19337.
It registers the `DiscordPresence` singleton. It does not initialize a client until
`start(application_id)` is called, and never requests OAuth/account linking.

The owner-provided SDK is excluded from Git. `sdk_manifest.json` records the
archive and selected header/library/runtime hashes. Expected files:

```
sdk/include/discordpp.h
sdk/include/cdiscord.h
sdk/lib/release/discord_partner_sdk.lib
sdk/bin/release/discord_partner_sdk.dll
sdk/License-Notices.txt
```

Use the matching SDK DLL next to both editor and exported executable, and ship
the SDK's License-Notices.txt. The module currently supports Windows x64 only.
The DLL dependency is mandatory for these binaries; the Discord desktop app is
optional. SDK build files and headers do not need to ship with the game.

Build from the engine root with the existing Steam SDK present:

```
scons platform=windows target=editor arch=x86_64 d3d12=no angle=no accesskit=no module_godotsteam_enabled=yes module_discord_presence_enabled=yes extra_suffix=discord -j8
scons platform=windows target=template_release arch=x86_64 d3d12=no angle=no accesskit=no module_godotsteam_enabled=yes module_discord_presence_enabled=yes disable_path_overrides=yes extra_suffix=discord -j8
```

Separate `.discord` binaries preserve the existing engine pair. C++20 is enabled
only for this module. A missing SDK disables this module; game release tooling
must verify actual singleton/method availability before exporting with presence enabled.

## Interface

- `start(application_id: String) -> bool`: create the client, or reuse the same app.
  This does not establish that Discord is open or a presence update succeeded.
- `set_activity(payload: Dictionary, request_id: int) -> bool`: enqueue one update;
  accepts `details`, `state`, `started_at`, optional `large_image` and `large_text`.
- `poll()`: pump SDK callbacks from the main thread each frame, then emit results.
- `activity_result(request_id, successful, message)`: SDK acknowledgement.
- `shutdown()`: invalidate pending callback targets, clear presence and release client.
- `get_sdk_version()`: actual loaded SDK runtime version.

The caller handles throttling/retries and must not equate enqueue success with
confirmed presence. Only one request is permitted in flight. Callbacks hold a
weak mailbox rather than an engine Object pointer, so shutdown invalidates old
results. No game state or credentials belong in this module.

Upgrade the SDK headers, import library and runtime together; update the receipt
and version after checking actual APIs, then repeat editor/export validation.
