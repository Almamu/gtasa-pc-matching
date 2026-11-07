# A dead pointer for a fourth byte is a self-assignment

Family: loops

**Symptom:** a loop over RGBA pixels that writes bytes 0, 1 and 2 has a frame 4 bytes bigger than ours and other registers,
and before the loop the original works out a strength-reduced pointer for byte 3 (`sub eax, esi` / `add eax, 3` /
`mov [esp+10h], eax`) and overwrites that slot straight away with the loop count. `CCarFXRenderer::InitialiseDirtTexture`
(`5d5bc0`, #221) with Android's three statements came out at `sub esp, 24h` against `sub esp, 28h`, with the pixel pointer
in `esi` instead of `edi` and `i` in `edi` instead of `ebp`.

**Try:** a statement on the fourth byte that the optimiser drops: `pPixelData[pixelIndex + 3] = pPixelData[pixelIndex + 3];`
after the other three matched it byte for byte. It isn't in Android's source, so it's marked FAKEMATCH (#614).
