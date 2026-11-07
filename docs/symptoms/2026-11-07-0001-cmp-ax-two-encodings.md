# cmp ax, imm in two encodings

Family: flow

**Symptom:** the same `cmp ax, 1` is `66 83 F8 01` in the original where `cl` gives `66 3D 01 00`. Both are 4 bytes, so nothing moves, and only the bytes differ. CDarkel's FrenzyOnGoing, ThisPedShouldBeKilledForFrenzy and ThisVehicleShouldBeKilledForFrenzy have it, while ResetOnPlayerDeath in the same file has the `66 3D` form and matches.

**Try:** nothing found. A local copy, casts on either side, enums, char constants, an if, inline functions and a two-value switch (which goes through `movzx`) all give `66 3D`. All three are drafts.
