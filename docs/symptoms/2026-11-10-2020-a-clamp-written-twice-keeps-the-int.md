# A clamp at zero written out twice keeps the int in eax

Family: locals

**Symptom:** a function returning a short ends in `movsx eax, ...; shl eax, 1; xor ecx, ecx; test eax, eax; setl cl; dec ecx;
and eax, ecx; ret`, and yours has `and ecx, eax; mov ax, cx`, from a local holding the value (`Int16 n = x * 2; return n < 0 ? 0 :
n;`, or an `int32` local, or `n = n < 0 ? 0 : n; return n;`). `CPad::GetBrake` (540080) and `CPad::GetAccelerate` (5403f0), #38.

**Try:** no local, with the expression written twice: `return NewState.RightStickY * 2 < 0 ? 0 : NewState.RightStickY * 2;`
matched both (`-NewState.RightStickY * 2` for the accelerator). `if (n < 0) n = 0; return n;` came out 12 bytes shorter.
