# A nop before a short word compare

Family: tools

**Symptom:** a scan-code test reads `nop` then `cmp word ptr [ms_nCurrentScanCode], -1` (`90 66 83 3D xx xx xx xx FF`),
where every other copy of `CWorld::AdvanceCurrentScanCode` in the binary, and cl, have the 9-byte
`66 81 3D xx xx xx xx FF FF`. The rest of the function matches. Seen in `CWorld::ProcessVerticalLine` (`5674e0`); its
neighbour `ProcessVerticalLine_FillGlobeColPoints` (`567620`), the same code, has cl's form and matches.

**Try:** nothing in the source: it's another rewritten-bytes form, as in
[some-of-the-original-isnt-what-cl-emits](../decompiling.md). Leave the function a draft.
