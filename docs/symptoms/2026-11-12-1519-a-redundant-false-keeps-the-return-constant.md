# A redundant `= false` keeps a constant return beside a register zero

Family: locals

**Symptom:** a bool function where a zero sits in ebx (`xor ebx, ebx`, `push ebx` for NULL arguments, `cmp al, bl`, the
failed path's `mov al, bl`), but one arm returns false with its own `xor al, al` placed BEFORE the member store that uses
bl. Constant returns everywhere lose ebx entirely (pushes become `push 0`); one `bResult` returned at the end shares the
failed path's `mov al, bl`.

**Try:** keep the result local, and in the arm that sets the member write `bResult = false;` again (though it already
holds false) before the member store, with `else bResult = true;`. Both changes are needed: the redundant assignment
after the store gave the right ends with the store first (2 instructions off), before it matched
(`CAEVorbisDecoder::Initialise`, 5024d0).
