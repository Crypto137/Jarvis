# Jarvis

Jarvis is a code extension mod for the Marvel Heroes game client.

Supported client builds:

- 1.48.0.1712

- 1.52.0.1700

- 1.53.0.203

This project is currently very early in development and is intended to be used primarily for development purposes at this stage.

## Features

- Game data in pak (`.sip`) archives can now be overriden without modifying the original files via the new `-patchpak` launch argument.

- Restored `-authserver`, `-authserverport`, and `-authurl` launch arguments, which can be used to directly connect to a game server without a reverse proxy.

- Enabled resolution selection up to 8K via the in-game options menu.

- Implemented UI scaling when rendering in resolutions above 1080p.

- Added a Dear ImGui based configuration menu, toggleable via the `F8` key.

- Various bug fixes.
