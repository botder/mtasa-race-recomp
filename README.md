# MTA:SA Race

A reconstruction of the official release of MTA:SA Race 1.1.2, the racing multiplayer modification for Grand Theft
Auto: San Andreas: client, server and map editor.

## Building

Requirements: Windows, CMake 3.20+, Ninja, and the compilers in `toolchain\vs2003` and `toolchain\vs2003-sp1`.

```
cmake --preset release
cmake --build --preset release
```

The packaged build (binaries and the files of `package\`) is written to `build\dist`.

| Toolset | Targets |
|---|---|
| VS 2003 | `CEGUIBase`, `CEGUIFalagardBase`, `DirectX9GUIRenderer`, `libcurl`, race and editor `Client.dll`, `MTA Server.exe`, server `net.dll`, `race.dll` |
| VS 2003 SP1 | `Multi Theft Auto.exe`, `core.dll`, `game_sa.dll`, `multiplayer_sa.dll`, client `net.dll` |

CMake allows one compiler per build tree, so the top-level project runs one sub-build per toolset
(`build\vs2003`, `build\vs2003-sp1`). To work on the targets of one toolset, build its tree directly,
for example `cmake --build build\vs2003-sp1 --target core`.

## Running the client

Start `build\dist\Multi Theft Auto.exe`. On the first start it asks for the GTA directory and for the MTA
directory (`build\dist`, the folder with `mods`).

Unlike the original, the loader and `core.dll` use the client files in `build\dist\MTA`, not in the `mta` folder of
the GTA: San Andreas installation, which stays unchanged.

## Installer

The installer needs [NSIS](https://nsis.sourceforge.io) 3.x. Build the project first, then run:

```
makensis installer\nightly.nsi
```

This packs `build\dist` and the default data files of `package\` into `build\MTA-Race-Setup.exe`, which installs
everything into one folder and leaves the GTA directory unchanged.

- `/DNO_SERVER`: client without the server.
- `/DNO_CLIENT`: server only, written to `build\MTA-Race-Server-Setup.exe`.

## Options

Pass these to `cmake --preset release`:

- `-DMTA_DIST_DIR=<dir>`: where the packaged build goes.

A build copies `package\` to the packaged build, but keeps an existing `MTA\blue.conf`.

## License

[GPL-3.0](LICENSE). The code in `third_party\` has its own licenses.
