# 2026-11-11: CPhoneInfo::Update's ringing flag in one expression (fm8g)

**Done:** sa_modern#1224: `bIsRinging = !bPickingUpPhone && (CTimer::GetTimeInMilliseconds() / 1880) & 1;` matches, in place of
the flag cleared and then set in an if.

**Tried and left:** sa_modern#1111, sa_modern#1029, sa_modern#1212, sa_modern#1008, sa_modern#1037, sa_modern#1587 and sa_modern#1092, with what was tried in their comments.
CVector::MagnitudeSqr with its return in parentheses doesn't move the order of its squares. DotProduct with its return
in parentheses closes sa_modern#1092 and lets LiesInsideBoundingBox take Android's text, but flips CAutomobile::ProcessSuspension.
