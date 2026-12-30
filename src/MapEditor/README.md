# mods/editor/Client.dll

State: **all source recreated**, all but 4 of MTA's functions identical. Not in any public repository, so it was reconstructed from the disassembly.

| Directory | Contents |
| --- | --- |
| `editor/` | Module entry, console commands, menus, map files, editor camera, elements and race tester |
| `../Shared/shared_logic/` | Client classes shared with `mods/race/Client.dll`. `MTA_MAP_EDITOR` marks where the editor behaves differently |
| `../Shared/sdk/mod/` | Interfaces of core, game_sa and multiplayer_sa as far as the mods use them |

Names come from strings, from the archive's later deathmatch client and, where neither helped, from the function's behaviour. `Unknown..` marks
members and functions whose purpose is not known.

## Compared with the original (2026-12-28, built with `toolchain`, RTM 3077)

These results, and the notes on order below, are from before `shared_logic/` was merged with the race module's copy.

| Part | Result |
| --- | --- |
| Functions | 1270 of 1326 identical and in the place that follows from the functions before them, runtime library included |
| File size | the same, 212,992 bytes |
| `.text` | 16 bytes smaller, because of `CEditorCamera::UpdateTarget` |
| `.rdata` | same size |
| `.data` | 32 bytes smaller |
| Rich header | same tool versions. 81 C++ objects instead of 95 |

Bytes at equal offsets are not a useful measure here: one function in another place shifts everything up to its counterpart.

Four functions still differ:

| Function | Address | Difference |
| --- | --- | --- |
| `CElementEdit::ProcessMessage` | `0x10008120` | order of `push 0` and `mov ecx, esi` before one call of `Deselect` |
| `CElementEdit::DoPulse` | `0x100087a0` | one local variable in another stack slot, order of two instructions |
| `CClientStreamSectorManager::SetCurrentSector` | `0x10017000` | order of two loads |
| `CEditorCamera::UpdateTarget` | `0x1000cb70` | 1143 instead of 1164 bytes: the compiler merges the two line of sight calls. About 20 variants (flags, nesting) did not change that |

## Order

- There is no precompiled header. With one for `StdInc.h`, far more functions move (28 instead of 2 in `CEditor.cpp`).
- `Destroy` of `CClientRadarMarker` is defined at the end of the `.cpp` file, not in the class: functions that inline it come after those that do not.
- The text effects have empty destructors inside their classes.
- Still in another place: `Update`, `MoveUp`, `MoveDown` and `SelectIndex` in `CMenuPage.cpp`, `CEditor::Callback_ModelDirectory`, and single
  functions in about 15 files. The linker also keeps other copies of some identical small functions.

## Things that are in the source only to match

The order of the runtime library's objects follows the first reference to them, also from functions that the linker removes. The original has
library code that nothing uses, so it was linked from more files than its remaining code shows:

- `editor/HeapTrace.cpp`, `../Shared/shared_logic/CConfig.cpp`, `CClientCRC32Hasher.cpp`, `Utils.cpp` and `CClientCivilian::GetRotation` are not used. The
  library functions they need are observed, their names and contents are guesses.
- 14 more C++ objects are missing. Nothing in the DLL shows what they contained.
- `CClientCamera::Move` reads the distance through a pointer, and `CRaceEditor::DoPulse` copies `m_pData` to a local before each search.
- `CVector::operator-` has a named local, because the compiler then does not inline it in `CClientCheckpoint::SetPosition`.

## Run in the game (2026-12-28)

The menu, the map list, loading the map "master race" (425 elements) and the element list look the same with the original and the rebuilt
files. Saving a map was not tested.
