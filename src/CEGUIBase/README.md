# CEGUIBase.dll

State: **matching**. A clean build equals the shipped file in every section.

## Result

Built with the RTM toolchain (build 3077), like the original. Built again on 2026-12-28 with the same result.

A clean build equals the shipped file in every section, the PE header and the Rich header. The only
differing bytes (61 of 1,495,040) are the link timestamps and the PDB id and path.

The source is CEGUI **0.4.1**, although the original directory was called `cegui_mk2-0.4.0`, plus these changes, most of
which are in the archive's customized version:

- `MousePassThroughEnabled` window property with `Window::getTargetChildAtPosition`, used for mouse input in `System`.
- `Window::addChildWindow` ignores a window that is added to itself.
- New classes `ListboxNumberItem` and `ListboxImageItem`. The default text colour of the number and text items is
  black (`0xFF000000`); the archive has white.
- `MultiColumnList` sorts with the items' own comparison operators.
- Small changes in `Editbox::onCharacter`, `Scrollbar::onScrollConfigChanged` and `TabControl::performChildWindowLayout`.
- `CEGUI_WITH_XERCES` is defined.

Later MTA additions in the archive that the shipped DLL does not have were left out: the `RedrawRequested` event, "fast" list
rows, column sizing per segment, public `MultiLineEditbox` internals and the static library changes.

## References

No wrong call, text, number or jump was found on 2026-12-28. That was with SP1. With RTM the whole file matches, references included.
