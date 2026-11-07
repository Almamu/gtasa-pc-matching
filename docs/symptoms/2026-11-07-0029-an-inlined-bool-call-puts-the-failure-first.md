# An inlined bool call in `if (!f()) return false;` puts the failure first

Family: flow

**Symptom:** a validity check ends in `cmp / jle` to a `mov al, 1 / pop esi / ret` laid out last, with the failure (`xor al,
al / pop esi / ret`) falling through right after the compare. Writing the test out (`if (p) { int32 i = ...; if (i >= 0 && i
<= n) return true; } return false;`) always gives the opposite: `jg` to the failure, and the success first. Seen in
`IsDummyPointerValid` (`532730`, #150), where some 30 shapes of the written-out test (early returns, `||` and `&&`, nested
`if`s, `?:`, inverted conditions, `if`/`else` on a flag) all came out success-first, and Android's own `bool bValid = false; ...
bValid = true; return bValid;` keeps the `false` in `bl`.

**Try:** call the function that already holds the test, defined above so that it inlines, and branch on its result: `if
(!IsDummyPointerValid_NotInWorld(pDummy)) return false; return true;` matched (FAKEMATCH #613, as Android writes it out).
`return IsDummyPointerValid_NotInWorld(pDummy);` doesn't: it keeps the callee's own layout, with its early `xor al, al / ret`
for null. `IsObjectPointerValid` (`5a2c20`) has the same failure-first shape around an inlined `IsValidPtr`, and Android
writes that one as `if (!IsObjectPointerValid_NotInWorld(pObject)) return false;`.
