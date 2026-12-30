# Building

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

The loader expects the client files (`build\dist\MTA`) in the `mta` folder of the GTA: San Andreas installation.
Without that folder it reports "Could not start Grand Theft Auto: San Andreas". Copy the contents of
`build\dist\MTA` there, then start `build\dist\Multi Theft Auto.exe`. On the first start it asks for the GTA directory and for the MTA
directory (`build\dist`, the folder with `mods`).

## Options

Pass these to `cmake --preset release`:

- `-DMTA_DIST_DIR=<dir>`: where the packaged build goes.
