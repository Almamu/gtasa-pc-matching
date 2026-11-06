# A sub and je on a field is a switch

Family: flow

**Symptom:** the original tests a field against one value with `sub ecx, 2` / `je`, where an `if (x == 2)` (or `!= 2`)
gives `cmp ecx, 2` and `jne`. Seen in `CameraUpdateZShiftScale` (`7ee200`, #359), whose SDK object (48 build 9044) has the
game's bytes.

**Try:** `switch (x) { case 2: ...; break; default: ...; break; }` gave the `sub`/`je`, with the `case` arm placed after the
`default` one as in the original. It's marked FAKEMATCH there (#459), as Android has an `if`.
