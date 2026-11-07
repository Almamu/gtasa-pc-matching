# max and fabs are CMaths::Min and CMaths::Abs

Family: calls

**Symptom:** `?Min@CMaths@@SAMMM@Z went to max` or `?Abs@CMaths@@SAMM@Z went to fabs`, with the bytes right.

**Try:** `404330`'s code keeps its first argument when it's the smaller, so it's `CMaths::Min`, and `406d10` is `CMaths::Abs`, so both now
have Android's name as a second label, `_ZN6CMaths3MinEff` and `_ZN6CMaths3AbsEf`. This confirms what
[max_0](2026-11-06-2155-max-0-is-cmaths-max.md) suggested. `--accept` can still write the alias as plain `max`, which links somewhere
else and shows up as 4 bytes differing in the build: set it to `?Min@CMaths@@SAMMM@Z,_ZN6CMaths3MinEff` by hand.
