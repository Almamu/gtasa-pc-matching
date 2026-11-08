# __floor is CMaths::Floor's out-of-line copy

Family: calls

**Symptom:** a call to `__floor` (`406ce0`: `fld [esp + 4]`, `fstp qword ptr [esp]`, `call _floor`), and in the
nonmatching link `undefined reference to ?Floor@CMaths@@SAMM@Z`, from a function that calls
`CMaths::Floor`.

**Try:** `406ce0` is `CMaths::Floor` with `floorf` inlined in it. Add `?Floor@CMaths@@SAMM@Z,__floor` to the unit's
`config/aliases` file, as `CPlayerInfo::Process` (`56f8d0`) needed: its four sector bounds call the copy, as the
original does.
