# A sum of members ignores the order in the source

Family: order

**Symptom:** in `CEscalator::Update`, `a + b + c + 10` loads `c` before `b` where the original loads `b` first, and `a + b + C` loads
the local before `b`. The output stayed the same with the terms in any order, with brackets, and with `StepC` built up in separate
statements. `CEscalator::SwitchOff`, which sums the same three members, matches.

**Try:** nothing found yet, so `CEscalator::Update` is a draft. It's not the source order of the terms, nor where `SwitchOff` sits
in the file.
