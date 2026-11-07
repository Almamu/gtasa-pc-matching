# A second label answers the name check without touching the callers

Family: tools

**Symptom:** `?Max@CMaths@@SAMMM@Z went to max_0`, with the bytes right, as in
[max_0 looks like CMaths::Max](2026-11-06-2155-max-0-is-cmaths-max.md), where a second label was only proposed. 36 asm files name
`_max_0`, and each is a file some pull request may be deleting.

**Try:** add the mangled name to the one file that defines it, `public _ZN6CMaths3MaxEff` and `_ZN6CMaths3MaxEff:` under `_max_0:`, and
run `build.py` once so that the map has it. `CPlayerPed::HandleSprintEnergy` then compares clean. Any label at the address will do,
as the check goes through all of them. For a label with few callers, renaming is still simpler: `CObject__isTargetable` became
`_ZN7CObject14CanBeTargettedEv` in 4 files.
