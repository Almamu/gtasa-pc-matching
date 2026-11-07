# A conditional expression spills what an `if` keeps in a register

Family: locals

`CAETwinLoopSoundEntity::PlayTwinLoopSound` picks a start percent before a call and uses it after. Android has
`StartPercent = m_StartPercentFirst; if (StartPercent == -1) StartPercent = Random();`, which here took a saved register
and left the frame 4 bytes short. The original keeps the value in a stack slot, with a saved register going to an argument
used twice instead.

`StartPercent = m_StartPercentFirst == -1 ? Random() : m_StartPercentFirst;` gave the original's frame, its registers and
its slot, and read the member once. So when a value that survives a call is on the stack for no visible reason and a saved
register holds something less used, try writing the choice as `?:`.
