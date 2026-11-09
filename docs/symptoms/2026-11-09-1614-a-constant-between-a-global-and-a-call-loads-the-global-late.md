# A constant between a global and a call loads the global after the call

Family: order

**Symptom:** `CTimer::GetTimeInMilliseconds() + CGeneral::GetRandomNumberInRange(0, 1000) + 3000` loads the time into a
callee-saved register before the call (`mov ebx, [time]; call; lea ecx, [eax + ebx + 0xbb8]`), so `ebx` is pushed in the
prologue and the registers differ from there on, where the original calls first and loads the time after (`call; mov
ecx, [time]; lea edx, [eax + ecx + 0xbb8]`) and pushes `ebx` only further down. Writing the random part first changed
nothing. Seen in `CFireManager::StartFire(CEntity *, ...)` (`53a050`, #155).

**Try:** the constant before the call: `CTimer::GetTimeInMilliseconds() + 3000 + CGeneral::GetRandomNumberInRange(0,
1000)`. It matched.
