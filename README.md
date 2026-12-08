# Jarvis

Jarvis is a code extension mod for the Marvel Heroes game client.

Supported client builds:

- 1.48.0.1712

- 1.52.0.1700

- 1.53.0.203

This project is currently very early in development and is intended to be used primarily for development purposes at this stage.

## Features

- Overriding game data in pak (`.sip`) archives without modifying the original files via the new `-patchpak` launch argument.

- Restoration of `-authserver`, `-authserverport`, and `-authurl` launch arguments, which allow direct connection to a game server without a reverse proxy.

- A Dear ImGui based configuration menu, toggleable via the `F8` key.

- Various bug fixes.
