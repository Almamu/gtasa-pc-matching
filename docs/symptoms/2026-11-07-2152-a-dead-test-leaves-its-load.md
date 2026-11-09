# A test whose branches do the same thing can leave its load behind

Family: flow

**Symptom:** a chain of `&&` tests ends with a load that nothing uses: `CCarEnterExit::IsCarQuickJackPossible`
(`64ef00`) tests the door, the vehicle type, two virtuals, `CanPedOpenLocks`, `pDriver` and its `CharCreatedBy`, then
`mov al, byte ptr [esi + 0429h]` and falls into `xor al, al; ret`, the same as every failed test. The `if` returns false
and so does the code after it, so cl dropped the last test but not the load of its byte.

**Try:** a bit of that byte as the last condition (`!vehicle.m_nVehicleFlags.bIsVan`): any bit of it gives the same bytes
(`bTakeLessDamage` did too; `!bIsBus` didn't), so which one it was can't be read from the binary. Marked FAKEMATCH (#1038).
