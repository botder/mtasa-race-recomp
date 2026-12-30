# GUI classes of `core.dll`

Recreated from the `.text` range RVA `0x13710` to `0x16e75` of `MTA/core.dll`. In the 2008 archive these classes are a separate `gui.dll`; here they
are part of `core.dll` and work directly on CEGUI. The interfaces are in [`../../Shared/sdk/gui/`](../../Shared/sdk/gui/).

## Result

Compiled with SP1 and `/O2 /MT /EHsc /GS`:

- Every function in the range has a counterpart with the same machine code.
- The references agree too: calls, strings, constants and imported names in these functions were compared with the original.
- The functions of each object come in the order of the original.

Checked per object file. The whole `core.dll` was not linked yet, and nothing was run.

## Observed

- No runtime type information: the dword in front of each table that was checked (`0x44228`, `0x42850`, `0x426ac`, `0x440f0`, `0x440d4`, `0x44054`) is not a
  pointer to it. So `core.dll` was compiled without `/GR`.
- All element classes share one virtual function table at `0x44228` with 43 entries and no destructor. Derived classes add no virtual functions, so the
  linker merged their tables. Methods of the derived classes are called directly.
- `SetText` of a label is not virtual and takes a `CEGUI::String` by value. It hides the virtual `SetText` of the base class.
- `GetMaximumSize ( float&, float& )` asks CEGUI for the size instead of the maximum size. `CorrectEdges` uses the x position in the formula for y. Both mistakes
  are in the original, and also in the 2008 archive.
- A unique window name is the 4 bytes of a counter, followed by a zero. As a string it ends at the first zero byte.
- `CGUILabel` is allocated with 12 bytes, but its functions never use the last 4.

## Inferred

- The names. The original contains no names of these classes. Most come from the archive, `CGUIPool`, `CGUIPosition`, `CGUISize`, `CGUIRect` and all file names
  are ours. The link order is alphabetical, so the file of `CGUI` has a name between `CGUIListItem` and `CGUIMemo` (here `CGUIMain`), and that of the list
  between `CGUIMessageBox` and `CGUIStaticImage` (here `CGUIPool`).
- `CGUIGridList::GetUniqueHandle` and `CGUIStaticImage::Clear` are separate functions, because only then the compiler puts the other functions in the
  original order. They are always inlined.

## Open for the final link

Functions with equal code are merged by the linker. The original keeps `return [ecx+4]` at `0x15230`, the place of `CGUIListItem::GetListItem`. A trial link of
only these objects keeps `CGUIElement::GetWindow` instead, 16 bytes in `CGUIElement.obj`. Whether that also happens in the full link is not known yet.
