# server/mods/race/race.dll

State: **all of MTA's own code recreated**, the module links. The protector's own code is left out.

The shipped file is protected with EXECryptor, so everything here is compared with the unpacked image.
Addresses below are in that image.

| Files | Contents |
| --- | --- |
| `Server.cpp`, `CServer`, `CGame` | Library entry, main class |
| `CASE`, `ase/` | All Seeing Eye listing. The library is the original `ASEQuerySDK.lib` from the archive |
| `CAntiCheat`, `CAntiCheatDefinitions` | Memory checks for the clients, read from `anticheat_11.def` |
| `CMap*`, `CCheckpoint*`, `CObject*`, `CPickup*`, `CSpawnpoint*`, `CVehicle*` | Map files and their elements |
| `CRace`, `CMapVote`, `CVoteManager`, `CPlayer*` | Race logic, votes, players |
| `CConsoleCommands`, `CRemoteAdmin*` | Console and remote administration |
| `packets/` | 45 packet classes on the base class `CPacket`. `CPacket<n>` means the purpose is still open |
| `utils/`, `CMD5Hasher`, `CLogger`, `Utils` | Helpers |
| `sdk/` | Interfaces of the other modules. The bit stream interface comes from `src/ServerNet/sdk` |

## Compared with the original (2026-12-28, built with build 3077)

The shipped file is only available as an unpacked image, so headers and section sizes cannot be equal. Compared are the functions and what they refer to.
Following all references from the entry point and the exports, 1785 of 1805 pairs of code are the same. The others:

- The anti-cheat block (see below).
- `CRemoteAdmin::ProcessMessage` (4849 bytes): the stack order of two buffers and of two locals, and the alignment.
- `CGame::FinishNomination`: the same blocks, but the three temporary `CPacket50` objects have other stack slots and exception states.
- `CGame::Join`: one write of the exception state is missing (`0x10016266`).
- `CMap::CMap`, `CRace::Join`, `CRemoteAdmin::NotifyMap`: other registers or order of instructions.
- The rest are runtime functions that the original reaches over a jump, and one static initializer.

Several hundred variants of the source did not get closer for the six functions above.

Order of the functions: 86 are still at another place than in the original (153 before they were sorted). What was found:

- `/YX` puts most inline functions in place. A shared header with `/Yu` was worse (113 displaced).
- Four source files do not have the common header: `CHTTPResponse.cpp`, `CMD5Hasher.cpp`, `Utils.cpp` and `CVehicleDefaultColors.cpp`. That is
  inferred: with it the module has 88 static initializers, and the original has 84. The first three also match only without the header.
- 15 packet classes define `GetPacketID` and `GetFlags` in their source file and not in the header. Only that gives the order of the original.
- The rest are mostly identical functions of which `/OPT:ICF` keeps another copy, and functions in `CRace.cpp` and `CGame.cpp`.

- Both exports are the same. All imports of the rebuilt DLL are in the original, which has 8 more (see below).
- All texts in `.rdata` and `.data` are the same, except for the import names mentioned above.
- The rebuilt DLL runs in the rebuilt server: joining, chat, admin login, death, starting maps, mute, freeze and kick were tested with a small
  test client. In the game, with the rebuilt client files, joining, chat, driving, several maps, vehicle changes and repair pickups work
  (reported by the client test, with the build before the last changes to the functions above).
- Two test clients online at the same time (2026-12-28, current source): the second one gets a list with the ID and name of the first, and the
  first gets one with the second. When it joins during a race, the list also has the right vehicle and color. Chat reaches the other
  client, and leaving is reported with the right ID (packet 5). The position in the list is 0, 0, 0 until the player has sent its first
  movement, which the test client never does: `CRace::Start` does not store it, and its code is identical to the original at `0x1000aea0`.

## References checked (2026-12-28)

The function comparison leaves out what calls and addresses point to. Found and corrected:

- `CCheckpointPacket::Write` sent the size of a checkpoint as `floor ( size * 10 )`. The original sends `ceil ( size * 64 )` (`0x1001e889`). 84 of the 138
  maps set a size, so their checkpoints were too small for the players.
- `~CSpawnpointManager` deletes the spawnpoints (`0x10006d10`), and `~CVehicleColors` clears its list (`0x1001b1e0`). Both were missing.
- `CMapListItem` has an empty destructor: `CMapList::DeleteAll` checks for a null pointer (`0x10007ca0`).
- `CNitroPickup`, `CRepairPickup` and `CVehiclePickup` have no destructor of their own (`0x100180b0`).
- The constructor of `CAdminChatPacket` sets the text before the first byte (`0x1001f6b0`).

What still differs: the six functions above and the anti-cheat block. In the anti-cheat block only the calls in the readable parts could be compared; they fit.
Test: two maps were started with two clients, and the four checkpoint sizes compared in the packets are right (2.0 is sent as 128, 3.3 as 212).

The build with 3077 was tested in the rebuilt server with one and with two test clients (joining, chat, starting maps, mute, freeze, kick, leaving): no
errors, and the server shut down cleanly.

## Anti-cheat block

`0x100017d0` to `0x10005bb0` is compiled without optimization in the original (`#pragma optimize`), and parts of it are still obfuscated in
the unpacked image. The obfuscated functions were recreated from their behaviour in a CPU emulator:

- `CAntiCheatDefinitions::Load` and `Parse` were checked with 300 random definition files. The original and the rebuilt DLL
  gave the same return value, records and read position for all of them.
- `CAntiCheat::ProcessCheatReport`, `ProcessResponses` and `DoPulse` were checked with 300 random player states. Both DLLs made the same calls
  with the same arguments and left the same player data for all of them.
- The readable functions `CheckResponse` and `SendChecks` have the same logic, but another stack layout.

Definition file, a list of records until the end of the file:

| Field | Size | Notes |
| --- | --- | --- |
| type | 8 bits | stored with 9 added if the record starts in the first 32 bytes of the file |
| game version | 8 bits | 0 for all, 5 or 11 |
| address | 16 bits, filler byte, 16 bits | shifted to the left by one bit, and inverted if the lowest stored bit is set |
| compare flags | 8 bits | inverted, with `0xA0` added: 1 not, 2 equal, 4 greater, 8 less |
| number of values | 8 bits | with `0x7C` added |

Type 148 continues with three bytes and type 150 with eight. Both are loaded, but nothing in the module uses them. All other types
continue with:

| Field | Size | Notes |
| --- | --- | --- |
| value type | 8 bits | 0 dword, 1 word, 2 byte, 3 float, 4 bit, 5 checksum |
| offset | 16 bits | only type 147 |
| values | 32 bits each | byte order 2, 0, 3, 1, or 2, 3, 0, 1 if the first byte is at least `0x9C`. Inverted if the address is odd |
| bit number | 8 bits | only value type 4, at most 31 |
| length, blocks, gap | 32, 16 and 16 bits | only value type 5, at least one block |
| flags | 32 bits | 1 check on joining, 2 check always, 4 must be unreadable, 8 may be unreadable |

## Left out: the protector's code

`0x10001160` to about `0x10001480` is not recreated. It is inferred to be EXECryptor's SDK, as in race client, which has the same block. The 8 imports that
the rebuilt DLL lacks (registry access, file times, `MessageBoxA`) are the same 8 as in the client.

## Bugs of the original that are kept

- `CPlayerPingsPacket::Write` checks for a ping above 999 and equal to 0 at the same time.
- `CVehiclePuresyncPacket` sends turret angles for vehicle 564, but does not read them.
- `CMapVote::Vote` always returns false.
- The packet translator creates packet 21 for ID 2.
- The copy constructors of the anti-cheat records leave out one member each, so "may be unreadable" is random memory after copying.
- The anti-cheat determines a player ID for a check, but always sends `0xFF`, and packet 65 never writes it.
- `CPlayer::SetNick` and `CVoteStartPacket` free arrays with `delete`.
- A map "duration" below 10 seconds uses the default in milliseconds as seconds.
- The login ID comparison is never true, and the message about a nickname in use prints the IP address.
- Texts: "Max players must not exceed 32" although the limit is 40, a time format "HH:SS", a warning about `anticheat.def` although the file is
  `anticheat_11.def`, a missing argument in the message about an unknown checkpoint type, and a leftover `asd` debug print in the remote admin.

Names of classes, methods and parameters are mostly inferred. Members with `Unknown` in their name are placeholders.

## Virtual tables

The vtable checker pairs 62 tables with the unpacked original: 59 are identical. The other three (`CServer`, `CPlayerListPacket`,
`CCheckpointPacket`) have the same order and only differ in the code of a function. All 45 packet classes were also paired by their packet ID.
This check found functions that a search by function code can't show as missing: `CConsoleTextPacket::Read`, `CPacket53::Read`,
`CVehicleChangePacket::Read` and `CPacket29::Write`, plus the repair pickup's type, which is 0 (table `0x1003472c`, slot 2).
