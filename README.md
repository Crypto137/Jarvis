# Jarvis

Jarvis is a code extension mod for the Marvel Heroes game client.

Supported client builds:

- 1.48.0.1712

- 1.52.0.1700

- 1.53.0.203

This project is currently very early in development and is intended to be used primarily for development purposes at this stage.

## Features

- Implemented patch pak (`.sip`) archives, which can be used to override data in the game's default paks (`mu_cdata.sip` and `Calligraphy.sip`).
  
  - When the game requests a file, if it is present in the patch pak, it will be loaded from it.
  
  - This feature can be enabled using the new `-patchpak` launch argument.
  
  - By default the patch pak file name is `patch.sip`. This can be customized by including a different name in the argument (e.g. `-patchpak=customname.sip`). This can be used to install multiple game data patches for the different servers you are playing on.

- Implemented validation to make sure the client's game data mods match the server it is connecting to. This validation can be toggled server-side.

- Scaleform GFx (`.gfx`) files can now be placed in the `Marvel Heroes/Data/GFx` folder to be loaded instead of the ones stored in `.upk` archives. This can be used to create UI mods.

- Restored `-authserver`, `-authserverport`, and `-authurl` launch arguments, which can be used to directly connect to a game server without a reverse proxy.

- Disabled SHA hash verification for protected `.upk` archives. This enables modification of the following archives:
  
  - `Core.upk`, `Engine.upk`, `GFxUI.upk`, `IpDrv.upk`, `WinDrv.upk`, `GameFramework.upk`, `AkAudio.upk`, `Awesomium.upk`, `OnlineSubsystemSteamworks.upk`, `MarvelGame.upk`, `MarvelEntry.upk`, `Startup.upk`.

- Enabled resolution selection up to 8K via the in-game options menu.

- Implemented UI scaling when rendering in resolutions above 1080p.

- Added a Dear ImGui based configuration menu, toggleable via the `F8` key.

## Bug Fixes

- Fixed the crash on exit issue affecting pre-BUE versions of the game.

- Fixed an issue preventing login token encryption when running the game under legacy versions of Wine.
