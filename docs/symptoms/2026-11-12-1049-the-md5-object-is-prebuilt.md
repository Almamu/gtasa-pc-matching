# The MD5 object at 401000 is prebuilt, and can't be dual

Family: tools

**Symptom:** `MD5Init` (401000), `MD5Update`, `MD5Final` and `MD5Transform` open `push ebp; mov ebp, esp; sub esp, N;
push ebx; push esi; push edi`, reload every argument from `[ebp + 8]` before each use, mask a byte load with
`and eax, 0FFh`, jump to the epilogue and end in `leave`. The Steam exe has the same bytes at the same addresses (but for
SecuROM's swaps), so it wasn't recompiled for the 2014 port. `sub_401FBB`, `sub_403C14`, `sub_403C70` and `sub_403C88` are
hand-written assembly: arguments in `bh` and `esi`, results in the carry flag (`clc`/`stc; ret`), and a run of
`GetProcAddress` calls on globals.

**Try:** nothing gives those bytes. `MD5Init` written from the asm, under `#pragma optimize("", off)`, comes out of cl 13 as
`push ebp; mov ebp, esp`, then stores through `eax`, `ecx` and `edx` in turn, with the `= 0` folded into two stores and
`pop ebp; ret` (0x40 bytes against 0x4a), and `tools/dual.py` gives VC10 the same 0x40 bytes against Steam's `certain`
401000. Neither compiler made this object, so these ten functions stay in asm and aren't dual candidates. `sub_40374C` and
`sub_403902` are optimised code in the same range and weren't tried.
