# A member load's column shows which pointer it was read through

Family: locals

**Symptom:** a function casts its parameter to a local (`CHeli *pHeli = (CHeli *)pVeh;`). Android's text reads the
members through the parameter, and an unused local is needed to fix an operand order. In
CCarCtrl::SteerAIHeliTowardsTargetCoors (carctrl.cpp, #2518), without `Int32 nUnused` the distance's x term subtracts
its two `GetPosition().x` the other way round.

**Try:** read the member loads' columns in libGTASA's rows (`tools/lines.py ... --cols`). A load's column is where the
member name starts, so a base pointer one character longer moves every column by one. In SteerAIHeliTowardsTargetCoors
all of them fit `pHeli->`, never `pVeh->`:
- `if (pHeli->HeliRequestedOrientation` puts the load at 11349:13;
- the TargetCoors copy is at 11351:78;
- `pHeli->AutoPilot.TargetCoors.x` is at 11356:78, and `pHeli->GetPosition().x` at 103;
- in the distance, 11357:64/89 and 11358:43/68.

So the original read every member through pHeli. With `pHeli->` throughout and the pad removed, the logging compiler gives
the matched function's listing exactly (82 instructions, frame offsets resolved; scratch compile on 1ce02db95). With the
pad kept, the listing is the same too. Reads through a named local rank by that local's number, not the parameter's, and
that turns the commute the pad was there for. It isn't in the tree yet, because carctrl.cpp was under a live claim. Look
for the same thing wherever a pad or a probe sits in a function with such a cast: the columns decide which pointer each
statement uses.
