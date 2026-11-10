# Brackets keep a product's constants apart, with the same parse

Family: floats

**Symptom:** the original has `fild RandomSeed; fmul 0.4; fmul 1/32767`, and yours one `fmul` by a folded `0.4/32767`, or
`fmul 1/32767; fmul 0.4` in the other order. `0.4f * RandomSeed / 32767.0f`, `RandomSeed * 0.4f / 32767.0f`, `0.4f *
RandomSeed / 32767`, `RandomSeed * 0.4f * (1.0f / 32767)` and `0.4f * RandomSeed * (1.0f / 32767.0f)` fold; `0.4f *
(RandomSeed / 32767.0f)` and `(RandomSeed / 32767.0f) * 0.4f` multiply by 1/32767 first. Seen in `CPed::SetMoveAnimSpeed`
(`5dec10`, #23).

**Try:** `(0.4f * RandomSeed) / 32767.0f` matches, and so does `(RandomSeed * 0.4f) / 32767.0f`, though C parses them the
same as the unbracketed form: `cl` 13.00.9466 keeps the brackets until it folds. This is the table's `((x) * 180.0f) / PI`
row again, with an integer member as the operand.
