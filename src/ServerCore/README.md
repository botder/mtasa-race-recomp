# MTA Server.exe

State: **all source recreated.** Built with build 3077, like the original: 516 of 522 functions (runtime included) are identical, almost all at the same address, with the same
instructions, and 97.9 % of the section bytes are equal.

File size, section addresses and sizes, `.data`, the PE header (except timestamps), the Rich header counts and the order of the imports are the
same as in the shipped file.

The server core of `multitheftauto-archived` was the starting point. `sdk/` holds the interfaces that the server shares with `net.dll` and
the race module.

## What is left

`/OPT:ICF` keeps one of several identical functions, and picks another one than in the shipped file for six small functions.
Addresses that point behind them differ too.

The choice depends on the sizes and the order of all functions in the objects, also of those the linker drops, which cannot be seen in the shipped
file. With three unused functions, 516 functions are identical in `linkdiff.py` instead of 506 (see below). About 2000 other combinations were tried without an exact result.

## Inferred parts

- `UnusedLeaf` and `UnusedCaller` (`CModManagerImpl.cpp`, `sockets/CTCPImpl.cpp`) and `UnusedAdd` (`xml/CXMLAttributesImpl.cpp`) are not in the program, because the
  linker drops them. They stand in for unknown functions of the original. Names and contents are made up, and only their effect on the linker was tested.
- `ListenSocket` in `sockets/CTCPImpl.cpp` is not in the shipped code. The Rich header shows that the original used one more import in
  a dropped function, and with a Winsock call the import order becomes identical. Its name and content are unknown.
- `ChangeToModPath` and `ChangeToServerPath` in `CModManagerImpl` are always inlined. They are inferred from the import order.
- The assertion in `xml/CXMLAttributeImpl.cpp` must stay on line 29, because the line number and the path are compiled in.

## References checked (2026-12-28)

All references followed from the entry point (built with 3077): no wrong call, text, number, import or table in 630 functions.
