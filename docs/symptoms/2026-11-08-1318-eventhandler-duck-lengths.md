# CEventHandler's duck-forever responses push 0xe0ff or 0x967f, not Android's 0xffff

Family: game

**Symptom:** `push 0E0FFh` (or `push 967Fh`) as a `CTaskSimpleDuck` constructor's length where Android's source has
`0xffff`, so the constant looks wrong. The cracked exe has the same bytes (`cmpexe.py 4bc7d9:8`).

**Try:** use the asm's value. `0xe0ff` in the dead ped, anger, panicked ped and danger responses, `0x967f` in
`ComputeShotFiredResponse` (`4bc710`) and `ComputeGunAimedAtResponse` (`4c2840`), #88.
