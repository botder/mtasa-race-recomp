# MTA/core.dll

State: **all of MTA's own functions are recreated, and all but five have the same instructions.** The file links without errors, has the
original's size and the same imports in the same DLL order. 93 functions are in another place within their object, so the files differ in most bytes.
Full build on 2026-12-28: of 2,151 functions (libcurl and runtime library included) 2,106 have an identical counterpart, 1,207 of them in place.
All virtual tables match.

Tested in the game on 2026-12-28 together with the rest of the rebuilt set, by the thread that runs the client test: main menu, console (`help`, `ver` and
`time` print the same as with the original), joining, map vote, two maps, driving, vehicle change, chat, and the map editor with "master race" (425 elements).

The link needs `CEGUIBase.lib`, `DirectX9GUIRenderer.lib` and `libcurl.lib` in `build/` of the main checkout, the archive's
CEGUI for `xerces-c_2.lib`, and `d3dx9.lib` from the DirectX SDK of April 2007. Built with the SP1 toolchain, only
libcurl with the RTM one, like the original.

## What still differs

| Original | Function | Difference |
| --- | --- | --- |
| `0x2660` | `CChatLine::DoPulse` | two values stay in memory in the original |
| `0x2bd0` | `CChat` constructor | one value stays in `ebp` in the original |
| `0x9100` | `CLocalGUI::CreateObjects` | two numbers pass through a stack slot before they are pushed |
| `0xafa0` | `string::append`, from `CLogger.cpp` | calls `_Inside()`, which is inlined here |
| `0xcfb0` | `CModManager::HandleExceptionGlobal` | the place of one instruction |
| `0x10460` | `CServerBrowser::OnConnectClick` | saves two registers later |

- Detours: three functions (`0x1ad70`-`0x1b1ff` in the rebuilt file) differ. The original has them from a library built with Visual C++ 7.0.
- Rich header: 101 C++ objects of build 6030 instead of 109, the C and libcurl objects are the same number. The PE header starts at `0x128` in both.
- Order: lists 93 functions in another place. Sorting the definitions by the original addresses solved most cases in MTA's own files. The rest
  are mainly `CLogger.cpp`, `CChat.cpp`, the XML classes and the destructors of the model classes. In `CLocalGUI.cpp` the constructor had to come first.
- Variants that did not help: 19 for `CChatLine::DoPulse`, 4 for `HandleExceptionGlobal`.

## Details that decided the match

- `/O2 /MT /EHsc /GS /W3`, without `/GR`. Some files are built with `NDEBUG`.
- `/SAFESEH:NO`: the original has no load configuration directory. The probable reason is its older libcurl.
- Do not put CEGUI into a precompiled header: then the compiler no longer inlines functions of its imported classes.
- The window procedure passes a message to `DefWindowProc` when the GUI or the mod handled it. Only unhandled messages reach the game.
- `CCommands::Add` inserts at the front of the list.
- `CXMLNode` declares `GetTagContent` for text before the other overloads. Mods call it through the virtual table, so the order matters.
- `CLogger.cpp` contains functions that nothing calls. The linker drops them, but `string::append` in the original comes from this file.
- `0x9840`-`0xb373` is `CLogger` with the file stream functions of the C++ library.
