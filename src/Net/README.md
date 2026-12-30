# MTA/net.dll

State: **all source recreated, every function identical, relocated fields aside.** Built with SP1, like the original. 908 of 924 functions are in the
same order; the other 16 are small ones that sit at another place.

This directory holds MTA's own three files. RakNet (`third_party\raknet`) is shared with `server/net.dll`. The define
`MTA_NET_CLIENT` selects what differs in the client:

| Place | Client | Server |
| --- | --- | --- |
| `TIMEOUT_TIME` in `ReliabilityLayer.h` | 10000 | 5000 |
| Data of `BitStream` | `new[]` and `delete[]` | `malloc`, `realloc` and `free` |
| `SaveBanList`, `LoadBanList` (`banned.lst`) | absent | present |

Observed on 2026-12-28:

- Same file size (151,552 bytes), and the same 85 imports in the same order.
- All of MTA's own functions are byte-identical, relocated fields aside.
- `.text` has exactly the original's size. A diff pairs 908 of 924 functions. A move script finds the others elsewhere in the original, except
  `HandleRakNetPacket`, whose jump table it cannot compare. That function was compared by hand and is identical.
- `/OPT:ICF` keeps another copy of some identical functions. The choice depends on the number of functions in all objects, also of those that are dropped.
  The Rich header of the original counts one more C++ object than this build has (44 against 43). It left no code, so its contents are unknown.
- Because of the displaced functions the addresses after them differ, and the sections are not equal as a whole.
- `RakClient.cpp` and `RakPeer.cpp` match better without `/YX`, and `DataBlockEncryptor.cpp` with a reused header. This was found by trying all variants.

Names of classes, methods and parameters are inferred: the interface follows the later `CNet.h` in the archive, but has only 18 methods.
The rebuilt DLL ran in the game on 2026-12-28, together with the other rebuilt client files.

## References checked (2026-12-28)

No wrong call, text, number, import or table in 1046 functions. The same check
of `server/net.dll` (built with 3077) covered 1033 functions, also without a difference.
