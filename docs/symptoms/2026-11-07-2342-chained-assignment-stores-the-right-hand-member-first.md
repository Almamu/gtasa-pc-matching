# A chained assignment stores its right-hand member first

Family: order

**Symptom:** two bools set to the same constant come out as `mov al, 1`, then `mov [esi + 0Bh], al`, `mov [esi + 0Ch], al`,
where two statements give two `mov byte ptr [...], 1`. Seen in `CTaskSimpleGangDriveBy::PlayerTarget` (`621960`, #254).

**Try:** a chained assignment, with the member stored first on the right: `m_bInWeaponRange = m_bInRangeToShoot = true;`
gave `[esi + 0Bh]` (m_bInRangeToShoot) then `[esi + 0Ch]`, and matched; `m_bInRangeToShoot = m_bInWeaponRange = true;` got
the two stores the other way round.
