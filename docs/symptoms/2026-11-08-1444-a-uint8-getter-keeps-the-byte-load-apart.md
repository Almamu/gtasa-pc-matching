# A uint8 getter keeps a byte load apart from its compare

Family: calls

**Symptom:** `mov al, byte ptr [edx*4 + ms_aInfoForModel+10h]; cmp al, 1` where the original has the one
`cmp byte ptr [edx*4 + 8e4cd0h], 1`, the inlined `CStreaming::HasModelLoaded` in `CStoredCar::RestoreCar` (`447e40`, #44).
The 1-byte difference also turns the loop padding after it from `jmp short` + `lea ecx, [ecx]` into a 4-byte `lea`.

**Try:** give the getter Android's `int32` return: `CStreamingInfo::GetStatus()` returned `uint8` on PC, and with
`int32 GetStatus() { return m_status; }` cl folds the load into the `cmp` and the function matches. The full build still
matched after the change, so the other `HasModelLoaded` callers don't depend on the `uint8`.
