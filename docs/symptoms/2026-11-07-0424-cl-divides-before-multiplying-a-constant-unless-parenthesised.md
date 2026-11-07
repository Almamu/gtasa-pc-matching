# cl divides before it multiplies by a constant, unless the product is parenthesised

Family: floats

**Symptom:** the original multiplies by a constant and then divides by a variable (`fmul dword ptr [16383.0f]; fdiv
dword ptr [esp + 0x1c]`), and the compiled code does the division first (`fdiv dword ptr [esp + 0x1c]; fmul dword ptr
[16383.0f]`), from `a * 16383.0f / b`, in `CAEAudioHardware::RescaleChannelVolumes` (`4d8990`).

**Try:** parenthesise the product: `((6.4f - x * 0.8f) * 16383.0f) / fTotalCompressableVolume` gives the original's
order, where the same expression without the outer parentheses, which C++ already evaluates left to right, comes out
with the division first. Seen with both 3.0f and 6.4f as the first constant.

Seen again in `CSprite::RenderOneXLUSprite` (`70d000`): Android's `u[count] = 1.0f - offset * 0.5f / SizeX;` came out as
`fdiv SizeX; fmul 0.5f` where the original has `fmul 0.5f; fdiv SizeX`, and `1.0f - (offset * 0.5f) / SizeX` matched. Only
the first of the function's two same-shaped statements came out reordered: with the `u` one parenthesised, the `v` one below it
turned wrong instead, and it took both parenthesised. `RenderBufferedOneXLUSprite` needed the same.
