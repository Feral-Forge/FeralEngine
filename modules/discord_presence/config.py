import os


def can_build(env, platform):
    sdk = os.path.join(os.path.dirname(__file__), "sdk")
    return platform == "windows" and env["arch"] == "x86_64" and all(
        os.path.isfile(os.path.join(sdk, path)) for path in (
            "include/discordpp.h", "include/cdiscord.h",
            "lib/release/discord_partner_sdk.lib", "bin/release/discord_partner_sdk.dll",
        )
    )


def configure(env):
    pass
