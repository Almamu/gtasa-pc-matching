# A case that returns keeps the shared tail

Family: flow

**Symptom:** two switch cases end in the same statements, and the original keeps the earlier case's copy and has the
later case jump back into it (`jmp` upwards into the middle of the earlier case), where ours keeps the later case's copy
and has the earlier case jump forward into it. The bytes are otherwise the same: 182 bytes off in
`CAutomobile::ProcessAI` (6b4800), where STATUS_PLAYER_DISABLED and STATUS_WRECKED both end in the steer, gas and alarm
setters and the function returns `false` after the switch. Putting the later case first in the source gives the
original's tail but moves the case.

**Try:** end the earlier case with the function's `return` in place of `break` (`return false;` there, as after the
switch). ProcessAI went from 182 bytes to one scheduling difference, which a float product's grouping fixed
(`(fRotForce * fStickY * CTimer::GetTimeStep()) * GetMatrix().GetUp()` where the roll's `fRotForce * (fStickX *
CTimer::GetTimeStep()) * ...` scheduled a `mov edi, eax` two instructions later).
