# Multi Theft Auto.exe

State: **matching.** Built with SP1, like the original, all sections are byte-identical. Only timestamps and the id and path of the PDB differ.

The archive's loader was the starting point. The shipped version is older: it has no check for unsupported characters in the paths, the
two path functions return the buffer instead of a number, and the splash dialog is smaller.

Observed on 2026-12-28:

- Same file size (192,512 bytes). `.text`, `.rdata` without the debug data, `.data` and `.rsrc` are byte-identical, and so is the Rich header.
- The path of the PDB is stored in `.rdata` and shifts what follows, so the build script uses a path of the original's length.

The rebuilt loader started the game on 2026-12-28, together with the other rebuilt client files.
