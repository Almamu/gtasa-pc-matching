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

**Also (`CGarage::Update`, 44aa50):** the `return` that decides it need not be in either case that shares the tail.
There, the respray and bomb shops' GSTATE_OPENEDWAITINGTOBEREACTIVATED checks and the impound's restore were
cross-jumped the other way round (3536 bytes off with the same instructions). Trying `return;` for each of the
function's 73 `break;`s in turn (nothing follows the outer switch, ~6 s each) found it: the outer switch's last case,
GARAGE_CLOSE_WHEN_EMPTY, ending in `return;` after its inner switch took it to 24 bytes. Brute force is cheap when nothing
follows the switch.
