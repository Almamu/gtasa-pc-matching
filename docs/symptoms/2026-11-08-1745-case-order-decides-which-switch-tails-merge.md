# Case order decides which switch cases' tails merge

Family: flow

**Symptom:** the original's switch cases end in `push <string>; jmp <shared>` where the shared block is `mov ecx, offset
TheText; call CText::Get; mov esi, eax`, reached from every case and falling into the code after the switch; ours repeats
`mov ecx; call; mov esi, eax; jmp end` in every case, 0xc9 bytes longer. Seen in `CMenuManager::DrawStandardMenus`'s
switch on the entry's action (`5794a0`, #181).

**Try:** the original's case order, read off the layout of the asm (cases appear in source order). cl merges the cases'
identical tails into the tail of the case that falls through into the code after the switch, so that case has to be the
last: with `MENUOPT_CONTROLMETHOD` (whose tail is a plain `Get`) last the function matched; with `MENUOPT_ANTIALIASING`
(ending in `CMemoryMgr::Free`) last, nothing merged and it was 0xd1 bytes longer.
