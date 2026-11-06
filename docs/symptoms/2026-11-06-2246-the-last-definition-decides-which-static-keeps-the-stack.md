# The last definition decides which static keeps the stack

Family: calls

**Symptom:** in two `static` functions that call each other, one takes its arguments in registers and the other on the stack,
and yours has them the other way round.

**Try:** Move the definitions. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `sa` and `sb` call each other
and an extern calls `sa`, in bodies too big to inline. Of the three definitions, the last one decides. If it's a static, that
one keeps the stack and the other gets registers (`ecx` and `eax` for two ints): true for extern, a, b and a, extern, b,
where `sb` keeps it, and extern, b, a and b, extern, a, where `sa` does. If the extern is last, `sa` keeps the stack
whichever static came first. This extends [static functions getting
registers](2026-11-06-2056-cl-gives-a-static-function-registers-for-arguments.md).
