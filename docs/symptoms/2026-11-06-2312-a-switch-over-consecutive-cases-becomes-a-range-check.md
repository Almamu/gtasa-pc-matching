# A switch over consecutive cases becomes a range check

Family: flow

**Symptom:** the original compares a value with each case for equality, one `je` after another (`cmp eax, edx` against
zero, then `cmp eax, 1`, `2`, `3`), and runs a few stores after the branch. Our switch, with cases 0 to 3 sharing one
body, gives `jl` and `cmp eax, 3`, and cl moves the stores ahead of the branch. A switch over three scattered values
(-6 alone, -7 and -2 together) gives compares in value order (-7, -6, -2), where the original tests -6, -2, -7.
Seen in `CAECutsceneTrackManager::StopCutsceneTrack` and `Service` (`4dbe80`, `4dbfb0`).

**Try:** an `if` chain in the original's compare order, `if (s == 0 || s == 1 || s == 2 || s == 3)` and
`if (t == -6) ... else if (t == -2 || t == -7)`, matched both. Tag it, as Android has the switches (#532).
