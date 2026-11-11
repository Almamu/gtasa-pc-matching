# A chained member-and-local assignment takes a stack slot of its own

Family: locals

**Symptom:** the frame is the original's size, but a run of float locals sits one slot off from the original through the
rest of the function (`[esp + 24h]` where the original has `[esp + 28h]`), starting at a statement like Android's
`BetaSpeed = StickBetaOffset = fRate * BetaSpeed + (1.0f - fRate) * StickBetaOffset;`. Seen in `CCam::Process_AimWeapon`
(`521500`, #26).

**Try:** two plain statements and the copies after them: `BetaSpeed = ...; AlphaSpeed = ...; StickBetaOffset = BetaSpeed;
StickAlphaOffset = AlphaSpeed;`. That moved every slot of the function back to the original's (65 differing instructions
to 24). With `1.0f - fRate` named once (`float fOneMinusRate = 1.0f - fRate;`) the original's `fstp` of it and the
reloads at each use came too. `CCam::Process_FollowPed_SA` (`522d40`) has the same blend with a stored `1.0f - fDiffMult`.
