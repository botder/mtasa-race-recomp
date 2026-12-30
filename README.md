# MTA:SA Race

A reconstruction of the official release of MTA:SA Race 1.1.2, the racing multiplayer modification for Grand Theft
Auto: San Andreas: client, server and map editor.

## Building

Requirements: Windows, Visual Studio 2026 with the "Desktop development with C++" workload (x86 tools and a
Windows SDK), CMake 4.2+ and Ninja (CMake and Ninja also come with Visual Studio).

Run these in the "x86 Native Tools Command Prompt for VS" (or "x64_x86 Cross Tools Command Prompt for VS"), which
puts the 32-bit compiler on the path:

```
cmake --preset release
cmake --build --preset release
```

The packaged build (binaries and the files of `package\`) is written to `build\dist`. All targets are 32-bit.
To build a single target, add for example `--target core`.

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
