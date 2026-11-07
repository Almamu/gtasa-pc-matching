# The same call in two arms can show as one with its `mov ecx` hoisted

Family: flow

**Symptom:** `test al, al; mov ecx, offset X; jne start; call Y; test al, al; je past; mov ecx, offset X; start: ...`, where `||`
gives the `mov ecx` only after the label.

**Try:** two copies of the call: `if (a) X.F(); else if (X.Y()) X.F();` matched in
`CAEAmbienceTrackManager::UpdateAmbienceTrackAndVolume`, where `if (a || X.Y()) X.F();` was 5 bytes off. The copies are merged,
and the `mov ecx` that both arms start with goes ahead of the branch.
