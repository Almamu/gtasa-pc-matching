# An inline getter reads its global before a call in the same expression

Family: order

**Symptom:** the original calls a function and only then loads a global for the same expression (`call
CPad::GetCarGunLeftRight; movsx; fild; fmul [ms_fTimeStep]`), where yours loads the global first and keeps it in a stack
temporary across the call (`mov edx, [ms_fTimeStep]; ... mov [esp+10h], edx; call ...; fmul [esp+10h]`).

**Try:** read the global directly instead of through its inline getter. In `CAutomobile::FireTruckControl` (729b60, #313),
`GetPad(0)->GetCarGunLeftRight() * CTimer::GetTimeStep() * k / 128.0f` loaded `ms_fTimeStep` before the call, and
`... * CTimer::ms_fTimeStep * k / 128.0f` matched. Storing the call's result in a local first matched too, but the global is
what Android's watercannon.cpp already reads elsewhere (`Update_OncePerFrame`).
