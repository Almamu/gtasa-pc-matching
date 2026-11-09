# A chained assignment picks which local stays in memory

Family: locals

**Symptom:** two locals set from the same value and then each offset in every case of a switch come out both in
registers (`lea ebx, [edi + 0x1f4]; add edi, 0x855`), where the original keeps the first in `edi` and the second in an
argument's stack slot (`mov eax, [esp + 0x28]; add edi, 0x1f4; add eax, 0x855; mov [esp + 0x20], eax`). Android has
`HitTimeMs = LandTimeMs = CTimer::GetTimeInMilliseconds();`. Seen in `CAEPedAudioEntity::HandlePedJacked` (`4e2350`, #124).

**Try:** the chain the other way round, `LandTimeMs = HitTimeMs = CTimer::GetTimeInMilliseconds();`, matched; so did
two separate statements, `HitTimeMs = ...; LandTimeMs = HitTimeMs;`. The order of the declaration didn't matter.
