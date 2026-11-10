# A switch's cases keep their temporaries in slots of their own

Family: locals

**Symptom:** `CTrafficLights::DisplayActualLight` (`49dab0`, #74) has two `CShinyTexts::RegisterOne` calls, each with
four `CMatrix * CVector` arguments, under the walk sign's state. Written as Android's `switch` (red, then `default`
falling through to green), with or without braces round each case, the frame was `0xfc` where the original's is `0x9c`:
the two calls' sixteen `CVector` temporaries got 0x60 bytes more, as if each case kept its own. cl also lowered the
switch as `je green; sub eax, 2; je red`, where the original compares with 2 first.

**Try:** an if chain on an `Int32` local: `Int32 PedLight = LightForPeds(); if (PedLight == LIGHT_RED) {...} else if
(PedLight == LIGHT_GREEN || (CTimer::GetTimeInMilliseconds() & 0x100)) {...}`. The two calls then share their slots,
and the inlined `LightForPeds` keeps its result in `al` (`movzx eax, al; cmp eax, 2`) as the original does. With a
`UInt8` local instead, cl threads `LightForPeds`'s returns straight into the two branches.
