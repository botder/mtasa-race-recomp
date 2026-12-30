# game_sa.dll

State: **all source recreated**. Every function of the original has a counterpart with the same instructions.

The archive's `game_sa` was the starting point. The shipped version is older and smaller: it has 73 of the archive's source files, fewer
virtual functions, and other parameters in several interfaces. Interfaces are in `../Shared/sdk/game/`.

Observed on 2026-12-28, built with SP1:

| Part | Result |
| --- | --- |
| Functions of MTA (below `0x10010000`) | the same set with the same instructions, apart from addresses |
| Imports | all in the same order |
| Rich header | the same, except for 83 instead of 94 C++ objects |
| `.data` | byte-identical |
| `.rdata` | larger by `0x40`, because the path of the `.pdb` file is longer |
| `.text` | same size, but identical functions are placed differently, see below |
| `.reloc` | directory within 4 bytes, section smaller by `0x14a`, so the file is one page (4 KB) smaller |

What does not match, and why:

- **Placement.** The classes forward hundreds of functions to their base classes, and the linker keeps one copy of the identical ones. It
  picks other copies than in the original, which moves the code behind them: only 1040 of 2066 functions at the
  expected place, and only 60 % of the bytes in the sections are equal.
- **11 objects are missing.** The original was linked from 11 more C++ files. Nothing in the DLL comes from them, so their content cannot be
  recovered. Linking 11 dummy objects changes which copies the linker keeps, so they are a likely reason for the placement.

Things that are in the source only to match:

- Every ped, vehicle, object and task class forwards all functions of its base classes explicitly (`Forward.h`, `// from the base class`).
- `TaskNamesSA.h` defines a static table, and 38 files include it without using it. The groups follow from gaps in the original's data.
- `ScriptCommands.cpp` holds a table of 1436 script commands that no code uses. Its values come from the original. All names in it, and the purpose
  of 88 empty bytes next to it, are guesses.
- `CGameSA::InitLocalPlayer` has an unused buffer, because the original has a security cookie there.
- `C3DMarkerSA::DeleteMarkerObject` is not called. Its `OutputDebugString` puts that import first.
- `CTaskSimpleDuckSA` has a constructor for an existing interface that nothing calls. It puts the virtual functions before the other constructor.
- `CPhysicalSA` leaves the functions of `CEntity` pure, and the finished classes forward them to `CEntitySA`, as in the original's table at
  `0x10018440`. `vtables.py` finds no other difference in the 167 tables, except for the code of `CGameSA::InitLocalPlayer`.
- `COffsets` has one initialization function per game version. The linker folds them into two.

The rebuilt DLL ran in the game on 2026-12-28, together with the other rebuilt client files.

## References

No wrong call, text, number or jump was found on 2026-12-28.
