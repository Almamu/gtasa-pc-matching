# An index kept as a local minus a constant gives sub/add around the address

Family: locals

**Symptom:** the original indexes an array with `idx` folded into the displacement once, then does `sub eax, 45h`, uses
`[eax*4 + array+30h]` (keeping that address in a register with `lea`), and `add eax, 45h` to get `idx` back for a call,
where cl folds every access as `[idx*4 + disp]` and keeps `idx` itself. `CHud::DrawVitalStats` (`589650`, #185) does this
with the weapon skill's `CStats::StatReactionValue` entries (`GetSkillStatIndex(...) - WEAPONTYPE_PISTOL_SKILL`, then +46
and +12).

**Try:** keep the difference as the local and add the constant back where the plain index is needed:
`Int32 nSkill = CWeaponInfo::GetSkillStatIndex(type) - WEAPONTYPE_PISTOL_SKILL;` with
`StatReactionValue[nSkill + 46] * StatReactionValue[nSkill + 12]` and `CStats::GetStatValue(nSkill +
WEAPONTYPE_PISTOL_SKILL)`, which matched.
