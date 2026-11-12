# A flag tested as `if (!flag) return NULL;` lays out the NULL return before the value's

Family: flow

**Symptom:** a chain of `==` tests that returns a member when any matches and NULL otherwise. The original's last
test is `je <return member>` with `xor eax, eax; ret` right after it and the member's `mov eax, [esi + x]; ret` last;
cl gives `jne <return NULL>` with the member's return first. `CTaskComplexEnterCar::GetCameraAvoidVehicle` (63a690),
16 type tests: `||`, `&&`/`!=`, a result variable, `?:`, separate ifs, early returns, a switch, and a flag set in the
chain then `if (flag) return member; return NULL;` all kept cl's order.

**Try:** the same flag, tested the other way round at the end: `bool b = false; if (...) { if (chain) b = true; }
if (!b) return NULL; return m_pTargetVehicle;`. cl threads the flag (no test of it is left) and lays the two returns
out in the order of the source's last statements, so the NULL return comes first and the function matched.
