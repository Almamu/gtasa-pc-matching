# Two early-return ifs push later than one with ||

Family: flow

**Symptom:** the body matches, but the prologue pushes `ebx` and `this`'s register at the top and the early `return` jumps to a shared epilogue at the end, where the original has a `return 0` of its own right after the tests, with `pop esi; ret`, and pushes the other two after it. `CPad::GetDisplayVitalStats` (5408b0), `GetWeapon` (540180) and `WeaponJustDown` (540250) came out like that from `if (DisablePlayerControls || bDisablePlayerFireWeapon) return 0;`.

**Try:** two `if`s, each with its own `return`. The tests compile the same, and all three functions then had the original's prologue and epilogues.
