# A one-case switch gives dec and jne

Family: flow

**Symptom:** the original copies a variable it still needs into another register and counts it down, `mov ecx, edi` / `dec ecx`
/ `jne`, to test it against 1, where ours has `cmp edi, 1` / `jne`. The copy is used for nothing else. Seen in
`CPlayerPed::SetupPlayerPed` (60d790, #243), with Android's `if (nPlayerNum == 1)`.

**Try:** `switch (n) { case 1: ...; break; }`, which gives exactly that sequence. It's a FAKEMATCH unless something shows it was
written that way (#925).
