# mods/race/Client.dll

State: **all of MTA's own code recreated**, 223 of 229 listed functions identical. The protector's own code is left out.

The shipped file is protected with EXECryptor, so everything here is compared with the unpacked image.

| Directory | Contents |
| --- | --- |
| top level | Module entry, `CClient` and the console commands |
| `logic/` | Race-only code: game class, race state, sync, pickups, scoreboard, ranking, admin, spectator |
| `../Shared/shared_logic/` | Code shared with `mods/editor/Client.dll` |
| `../Shared/sdk/` | Interfaces of the other modules. |

## Compared with the original (2026-12-28, built with `toolchain`, RTM 3077)

These results are from before `shared_logic/` was merged with the editor module's copy.

- 223 of the 229 functions are byte-identical, relocated fields aside. Compiler-generated functions and library
  templates are not in that list.
- 6 still differ:
  - Order of a few instructions: `CClientGame::InitializeGame`, `CNetAPI::ReadSmallKeySync`, `WriteSmallKeySync`,
    `CClientStreamSectorManager::SetCurrentSector`
  - `CScoreboard::Show` (2073 instead of 2089 bytes): the line below the headings keeps other values on the floating point stack, and the
    block for times of an hour or more is placed elsewhere. About 200 variants tried
  - `ReadVehicleSync` differs only in the stack slot of `vecNewSpeed`: the original has it before `vecPosition`. About 90 variants,
    also of the operators in `CVector`, did not change that
- Ref checker reports 0 wrong references. `CClientNetPlayer` has no destructor of its own, and `CClientTextDisplayEffect` has an empty one in the
  class: both follow from the calls in the deleting destructors (`0x1000fb90`, `0x10012e60`).
- Order checker lists 24 functions that sit in another place than in the original.
- The references were checked too (calls, imports, texts and numbers), because the comparison above leaves
  relocated fields out. This found two mistakes, now corrected: `Packet_PlayerSpawn`, `Packet_PlayerRespawn` and `Packet_PlayerUnfreeze`
  call `CClientVehicle::SetCollisionEnabled` (`0x10013c80`) for the vehicle, not `SetFrozen`, and five numbers in `CRace::DoPulse` were
  rounded. The other reports of the tool are equal library functions that the linker merged.
- The rebuilt DLL exports `InitClient` like the original. All of its 77 imports are in the original, which has 8 more (see below).
- The sections are not equal as a whole: code is missing (see below), a few functions have another size, and some small functions
  are placed elsewhere.
- A flag such as `bValid` or `bTeen` in place of a direct condition changes where the compiler puts a block. That was needed in
  `Packet_PickupHit` and `UpdateStatus`. `DrawNametags` passes its coordinates as expressions, without variables.
- `CRace::DoPulse` has no default case for the end reason, so an unknown reason would show an uninitialized text.

## Packet 65

`CPacketHandler65::ProcessPacket` (`0x10002bc0`, 1517 bytes) is still obfuscated in the unpacked image, so it cannot be compared byte
by byte. It was recreated from its behaviour in a CPU emulator. As a check, 300 random packets went to the original and to the rebuilt
function: reads, replies, sent packets and return values were the same for all of them. 17 of the packets point to invalid
memory, and both versions fail there at the same point. Its helper `GetModuleInformation` (`0x10002af0`) is readable and identical.

The packet is a list of checks by the server. The client answers each with a value (32 bits) and a flag that is set on failure, in packet 67:

| Type | Request | Value |
| --- | --- | --- |
| 7 | address (32 bits) | memory at the address |
| 42 | player ID (8 bits), offset (32 bits) | memory of the player's ped |
| 73 | player ID (8 bits), offset (32 bits) | memory of the player's vehicle |
| 147 | offset (16 bits), address (32 bits) | memory behind the pointer at the address |
| 150 | length (8 bits), module name XOR `0xAB` | always 0, the flag tells if the module is loaded |

Type (8 bits) and a checksum flag (8 bits) come first. With the flag, a length (32 bits) follows and another flag (8 bits) for a number of
blocks and the gap between them (16 bits each). Types 7 and 147 then answer with a CRC32, and only type 7 uses the blocks.
Any other type ends the packet without an answer.

## Left out: the protector's code

`0x10002770` to `0x10002a9f` is not recreated. It is inferred to be EXECryptor's SDK, linked into the module by its authors:

- `server/mods/race/race.dll` has the same block with the same function sizes.
- No readable code calls it.
- The original's export table still has room for 22 more names, all blanked out.
- The 8 imports that the rebuilt DLL lacks (registry access, file times, `MessageBoxA`) are not used by any readable MTA code.

Names of classes, methods and parameters are mostly inferred. `CPacketHandler57`, `CPacketHandler65`, `CVerifyModule` and members with
`Unknown` in their name are placeholders.
