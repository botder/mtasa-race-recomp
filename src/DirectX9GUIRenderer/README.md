# DirectX9GUIRenderer.dll

State: **matching**. A clean build equals the shipped file in every section.

## Result

Built with the RTM toolchain (build 3077), like the original. Built again on 2026-12-28 with the same result.

The rebuilt file equals the shipped one in every section, the PE header and the Rich header. The only
differing bytes (70 of 253,952) are the link timestamps and the PDB id and path.

The source is the renderer of CEGUI **0.4.1** without any change. The render target functions in the archive's customized version
are later additions that the shipped DLL does not have. The headers and libraries are from the December 2005 DirectX SDK.

## References

No wrong call, text, number or jump was found on 2026-12-28.
