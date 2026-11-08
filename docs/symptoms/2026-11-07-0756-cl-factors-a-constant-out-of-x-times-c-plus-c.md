# cl factors a constant out of `x * c + c`

Family: floats

**Symptom:** the source says `x * 0.5f + 0.5f`, and ours has `fadd 1.0` then `fmul 0.5`, where the original has `fmul 0.5`
then `fadd 0.5`. Often it also merges the `fmul` with another copy nearby.

**Try:** split it, with the product in a local of its own. `float keyTime = x * 0.5f; Call(keyTime + 0.5f);` keeps both
operations. Any order of the operands in one expression doesn't, and neither does a local for the whole sum.

Seen in `CAutomobile::NitrousControl` (`6a3ea0`), where the factored form also cross-jumped into the other
`DoNitroEffect` call. It's probably a workaround, so that one's tagged (#898).
