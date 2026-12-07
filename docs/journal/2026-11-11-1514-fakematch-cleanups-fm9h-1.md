# 2026-11-11: FAKEMATCH cleanups, sa_modern#471, sa_modern#481, sa_modern#588, sa_modern#707, sa_modern#830, sa_modern#842, sa_modern#901 and part of sa_modern#769

## Done

- `CGeneral::LimitRadianAngle` (sa_modern#471): `MAX(-25.0f, x)` then `MIN(25.0f, x)`, two statements.
- `CTimer::Update` (sa_modern#481): Android's compound assignment with its quotient in brackets, the documented form for a
  compound assignment's quotient.
- `COnscreenTimer::AddClock` (sa_modern#588), `CScriptResourceManager::AddToResourceManager` (sa_modern#901) and
  `CControllerConfigManager::GetFirstKeyboardControllerText` (sa_modern#842): `while` loops with the counter set where it's
  declared.
- `CMessages::InsertNumberInString` (sa_modern#707): the length loop is a `for` over the pointer.
- `CShadows::Init` (sa_modern#830): the index list is filled in a loop through a stepping pointer, which cl unrolls.
- `CTaskSimplePlayHandSignalAnim::ProcessPed` (sa_modern#769): `CObject::nNoTempObjects` is `uint16` now, so its cast went. The
  `pBlock` local in `~CTaskComplexPlayHandSignalAnim` stays tagged.

## Learned

- Three new symptoms: a counter zeroed ahead of other initialisers is a `while` loop, a loop unrolled into constant
  stores walks a pointer, and a length loop with its own pointer is a `for` over it. And the two-statement clamp.

## Next

- Commented without closing: sa_modern#470, sa_modern#534, sa_modern#703, sa_modern#746.
