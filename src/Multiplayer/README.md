# MTA/multiplayer_sa.dll

State: **all 385 functions listed in the map are recreated, 383 are identical at the same address, relocated fields aside.** Only the position of two
32-byte helpers from the C++ library differs.

Built with the SP1 toolchain, like the original. Observed on 2026-12-28:

- Same file size (77,824 bytes), same section sizes except `.reloc` (8 bytes shorter), `.data` identical.
- The compiler emits `list::_Buynode()` (0x100028a0 in the original) and the deleting destructor of `logic_error` earlier than the original does. All code
  between them moves by 32 bytes, which causes nearly all remaining differences in `.text`, `.rdata` and `.reloc`. The order of the member functions, the order of
  the standard headers, a precompiled header and other uses of the list were tried without success.
- The rest are timestamps and the id of the PDB.

The source starts from Multi Theft Auto v1.0 in the archive, reduced to what this older version contains. Details that decided the match:

- `InitShotsyncHooks` stands above its hook, and the constructor of `CPopulationSA` at the end of the file.
- `CMatrix_Pad.h` is included in the middle of `CMultiplayerSA.cpp`. That is inferred from the position of its functions.
- `Shared/sdk/game/Game.h` holds only the parts of the game interfaces that the multiplayer module calls. Methods that are not called have made-up names.
- `STORE_Unknown1`, `STORE_Unknown2`, `dwContextUnknown` and `bUnused` are variables that no code reads. Their names are made up.

## References

No wrong call, text, number or jump was found on 2026-12-28.
