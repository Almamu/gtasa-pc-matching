# A test after a loop moved into the loop body

Family: loops

**Symptom:** the original's `while (SizeRead < 1 && FrontEndMenuManager.CheckMissionPackValidMenu())` loop jumps back to
the call with `cmp edi, 1; jl`, falls through into `TheText.Load(false)`, and leaves to the code after it when the call
fails, with no second test of `SizeRead`. Android's `if (SizeRead >= 1) TheText.Load(false);` after the loop gives cl a
second `cmp edi, 1` on the call's exit, and a `break` after the `Load` gives a rotated loop.

**Try:** put the `if (SizeRead >= 1) TheText.Load(false);` at the end of the loop body: the loop condition is then known
on both exits. That matched `CTheScripts::Init` (468d50, #57).
