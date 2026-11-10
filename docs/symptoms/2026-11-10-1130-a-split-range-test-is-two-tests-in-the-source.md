# A split range test is two tests in the source

Family: flow

**Symptom:** the original tests a value as `cmp eax, 28h; jle ...; cmp eax, 29h; je ...`, i.e. `<= 40` or `== 41`, where Android has one `<= 41` (`m_eWeaponUsed <= WEAPONTYPE_SPRAYCAN`). With the one test, the blocks after it are laid out otherwise too. Seen in `CEventDamage::ReportCriminalEvent` (`4b3440`, #36).

**Try:** write the two tests as the original makes them: `m_eWeaponUsed <= WEAPONTYPE_DETONATOR || m_eWeaponUsed == WEAPONTYPE_SPRAYCAN`, in that order. cl doesn't merge them into one compare, so a split like that is in the source. The other order was 4 bytes off.
