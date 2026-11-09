# A null store after a delete that isn't skipped when the pointer is null

Family: flow

**Symptom:** `test eax, eax; je L` jumps over a virtual destructor call to a `mov dword ptr [esp+N], 0` that sets the
pointer to NULL anyway, where `if (p) { delete p; p = NULL; }` jumps past the store too.

**Try:** `delete p; p = NULL;` with no `if`: `delete` tests the pointer itself and the store follows unconditionally.
`CPlayerPed::SetRealMoveAnim` (`60a9c0`, the sprint anim after the idle is replaced) matched that way, where Android has the
`if`. Related: an `unsigned char` counter tested as `if (n > 0)` compiles to `test; jbe`, and `if (n)` to `test; je`
(`CPlayerPed::ProcessControl`'s `m_nCarDangerCounter`).
