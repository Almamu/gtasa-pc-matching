# A by-value return's default inside the switch

Family: flow

**Symptom:** a function returning a class by value (`CVector`) through a switch, where each case returns a copy of one
of two elements: the original shares the copy code between cases differently from cl (which case's `Get()` jumps into
which copy block), 80-100 bytes off whatever the cases' test forms.

**Try:** return the default value from the switch's own `default:` instead of after the switch, then sweep each case's
test sense (`<` / `>=`, `==` / `!=`) and form (if/return, ternary, else) together: no single change moves it, one
combination of the two matches. `CTaskComplexFollowPointRoute::GetNextWaypoint` (669420) matched with the other modes'
test as `if (p + 1 >= size) return Get(p - 1); return Get(p + 1);`, Android's TICKET_LOOP test and `default: return
CVector(0.0f, 0.0f, 0.0f);` (150 combinations batch-compiled, `helpers/gp3c/vb.py`).
