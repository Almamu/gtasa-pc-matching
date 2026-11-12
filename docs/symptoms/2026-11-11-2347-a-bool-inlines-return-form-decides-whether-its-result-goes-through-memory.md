# A bool inline's return form decides whether its result goes through a register or memory at the call site

Family: calls

**Symptom:** a call site of `CGeneral::GetRandomTrueFalse()` needs a local to come out right: the original stores the
`setl` result in a stack byte and pushes the dword (`mov [esp+4], dl; mov eax, [esp+4]; push eax`,
`Interior_c::Shop_PlaceFixedUnits` 59a030, #544), or does the `setl al; movzx edx, al` before loading the next
operand (`CHeli::TestSniperCollision` 6c6890, #1793), where Android's straight call gives `push edx` or loads the
operand first.

**Seen:** with Android's call sites, General.h's `return GetRandomNumber() < RAND_MAX / 2;` as
`if (...) return true; return false;`, as a bool local set in an if/else and returned, or as
`bool bResult = ...; return bResult;` matches both; `? true : false` and a `bool8` return type don't. None of them is
safe yet: the if/return form moves `CGameLogic::Update` (442ad0), `InteriorGroup_c::SetupPaths` (595590) and
Camera.cpp's run from 420da0 (plus the Stats.cpp and PedGroup.cpp pads), and the local form entryexits.cpp's run from
43ee60, Update and SetupPaths. So the body form is a lever on every caller at once
([2026-11-11-2133](2026-11-11-2133-header-parentheses-act-on-every-call-site.md)): look at what those three need under
it before taking it.
