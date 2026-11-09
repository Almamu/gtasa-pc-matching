# A case that assigns the default value keeps a block of its own

Family: flow

**Symptom:** a `switch` whose out-of-range path returns a value set before the switch (`xor al, al` or `fld fZero`
ahead of the `cmp`), and one case that sets the same value again in a block of its own (`xor al, al` then the shared
`ret`), where ours folds that case into the default. In `CAutomobile::IsDoorFullyOpen(uint32)`, `IsDoorClosed(uint32)`
and `GetDooorAngleOpenRatio(uint32)` (`6a63e0`, `6a6470`, `6a62c0`) the windscreen gets the separate block, while the
four doors tail-call the `eDoors` overload through the vtable. `bResult = false; break;`, `return false;`, `return
bResult;`, a qualified call to `CVehicle`'s inline, `FALSE` or an int result for the windscreen all fold.

**Try:** every case assigns the result and breaks, the doors' calls too (`bResult = IsDoorFullyOpen(FRONT_LEFT_DOOR);
break;` ... `case CAR_WINDSCREEN: bResult = false; break;`, then `return bResult;`). cl still turns the calls into tail
jumps, and the windscreen keeps its block. `IsDoorReady` and `IsDoorMissing`, whose windscreen gives `true`, match either way.
