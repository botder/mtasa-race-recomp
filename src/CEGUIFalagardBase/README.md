# CEGUIFalagardBase.dll

State: **all source recreated, all functions identical**. Only the order of 18 small helpers differs.

## Result

Built with the RTM toolchain (build 3077), like the original. All functions are identical, about 60 of 167,936 section bytes differ (99.96 % equal). The PE header, `.data` and `.reloc` are equal.

The source is the unmodified Falagard widget set of CEGUI **0.4.1** (only line endings were changed), with the file order, flags and
libraries of its Visual C++ 7.1 project. It uses the headers of [CEGUIBase](../CEGUIBase/README.md).

## The remaining difference

`FalModule.obj` contains 18 small helpers (`` `vector deleting destructor' `` thunks for the `EventSet` base, 16 bytes each, at
`0x100077a0`). The original has them in another order. That changes 33 bytes in the helpers and 27 bytes in the 17 vtable entries that
point to them. Checked: both files have the same set of helpers, and every such vtable entry leads to the same function.

Observed: the order is reproducible, but it changes with the length of paths and macro names given to the compiler, in steps of 16
bytes. `/O2` or `/Ox /GF /Gy`, warning options and compiling one or all files per call do not change it. Inferred: the compiler walks a
table ordered by memory address, so the original order depends on the folders of the original build machine. About 80 lengths and
option sets were tried without a match. On 2026-12-28 about 250 more builds were compared: the folders and flags of the
original Visual C++ project, project folders of 18 to about 150 characters (the original had 22), other include paths, response files, line endings and
unmodified CEGUI headers. Only the folder length, the flags and the headers change the order, and none of the orders was the original one. Because of this, a build in another folder can differ in the same 18 helpers.

The build with SP1 ran in the game on 2026-12-28, this one has not been run yet.

## References

No wrong call, text, number or jump was found on 2026-12-28.
