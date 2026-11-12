# A flag set by a test and checked once lays the two returns out in the order of the last statements

Family: flow

**Symptom:** a test (a chain of `==`, or `&&` of `||` groups) that picks between two returns, with the two return
blocks in the other order from the original's: in `CTaskComplexEnterCar::GetCameraAvoidVehicle` (63a690, 16 type
tests) the original has `je <return member>` with `xor eax, eax; ret` right after it, and cl gave `jne <return NULL>`
with the member's return first; in `CCarEnterExit::GetNearestCarPassengerDoor` (650bb0) the coach/bus block's door
tests jump forward to a `return false` placed after the `return true`, and cl put the `return false` first. `||`,
`&&`/`!=`, a result variable, `?:`, separate ifs, early returns, the test negated, nested ifs and a switch all kept
cl's order.

**Try:** let the test only set a flag and check the flag once, in the polarity that puts the original's FIRST return
in the `if`: 63a690 `bool bAvoid = false; ... if (chain) bAvoid = true; } if (!bAvoid) return NULL; return
m_pTargetVehicle;`, 650bb0 `if (tests) bFreeDoor = true; if (bFreeDoor) { ...; return true; } return false;` (the
function's own flag; a new local matches too). cl threads the flag, so no test of it is left. The other polarity
keeps cl's order (an earlier pass's "flag set in the chain" on 63a690 was that one).
