# A constant only a draft has has no label to go to

Family: tools

**Symptom:** a draft uses a `__real@` that its asm doesn't, so no alias row is right for it, and with none it reads 0 (`*a-drafts-constant-with-no-alias-is-zero*`). Five drafts did: `Render2dStuff` (cl folds `x / 448.0f * 180.0f` into one constant, where the original has both), `BoneNode_c::QuatToEuler` (`RADTODEG(atan2(0.0, 1.0))` in double), `FxEmitter_c::CreateParticle` (`0.001` where the original has `(double)0.001f`), `CCarGenerator::Setup` (`256.0f / 360.0f`, one bit over the `3f360b60` in the binary) and the `999999.9f` of the boats' wake search (6f2710), an immediate in the original.

**Try:** say what the asm has. A cast or a literal of the exact value does: `(double)0.001f`, `0.71111107f`, `(float)atan2(...)`. To stop a fold, read the scale from a `volatile` local, which cl sets with an immediate. For a float the original has as an immediate, assign through `*(int32 *)&f`. Don't alias a value to a variable with the same bytes: `999999.9f` is also what `CObject::fDistToNearestTree` starts as, at `8d0a20`, and that one changes.
