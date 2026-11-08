# Two members stored in the reverse of Android's order are one chained assignment

Family: order

**Symptom:** a run of stores matches Android's statement order except that two neighbouring members come out swapped,
`mov [esi+0bch], ebx` before `mov [esi+0b8h], ebx`, where Android has `Score = 0; DisplayScore = 0;`.

**Try:** `Score = DisplayScore = 0;`: `cl` stores the right-hand member first. `CPlayerInfo::Clear` (`56f330`, #50) has three
such pairs (`Score`/`DisplayScore`, `bTaxiTimerScore`/`m_bTryingToExitCar`, `TimesUpsideDownInARow`/`TimesStuckInARow`) and
matched with all three chained, as Android's own `MaxHealth = MaxArmour = 100;` beside them already is.
