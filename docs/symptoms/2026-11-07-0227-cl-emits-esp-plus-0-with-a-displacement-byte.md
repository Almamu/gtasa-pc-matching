# cl emits `[esp + 0]` with a displacement byte

Family: tools

**Symptom:** an asm file has `db 08Bh,044h,024h,00h ; mov eax, dword ptr [esp]`, the 4-byte form with a zero `disp8`, which ML
would assemble in 3 bytes, so it looks like a patched or hand-written instruction.

**Try:** write the code plainly: `cl` emits that form itself for a local whose slot ends up at `esp + 0`. `CCredits::RenderCredits`
(`5a87f0`) reads `PixelsDown` that way after `pop esi`, at its end, and matched with plain C++ and no workaround.
