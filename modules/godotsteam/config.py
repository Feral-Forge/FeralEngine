import os


def can_build(env, platform):
    supported = platform in ("linuxbsd", "windows", "macos", "server", "android")
    sdk_header = os.path.join(os.path.dirname(__file__), "sdk", "public", "steam", "steam_api.h")
    return supported and os.path.isfile(sdk_header)


def configure(env):
    pass


def get_doc_classes():
    return ["Steam", "SteamMultiplayerPeer", "SteamPacketPeer"]


def get_doc_path():
    return "doc_classes"
