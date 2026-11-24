# Reading a getter's member or static directly drops one pool of 32 temporaries with no code change, and two such rewrites still drop only one

Family: order

**Symptom:** a dead block or probe is there only to move C2's temporaries a whole pool, and you need some 32 to 74
fewer temporaries ahead of a site, with the code the same. `CCarCtrl::UpdateCarOnRails` (436540, #2730) without its
dead block has the seed at tv1085 and link2 at tv1098. The original's order needs the seed at 1011-1023 mod 1024,
62 to 74 fewer.

**Try:** replace inline getters with the reads they wrap. Each getter costs early temporaries of its own, which can
open a pool of 32
([11-14-2001](2026-11-14-2001-c2-opens-a-pool-of-32-numbers-when-a-symbol-class-runs-out.md)). c2t (#4092) measured
two rewrites, each with the code otherwise unchanged (91 bytes at +23f, as without the block):

- `CTimer::m_snTimeInMilliseconds` read directly in place of the five `GetTimeInMilliseconds()` calls;
- `->CoorsX / 8.0f` written out for the four `GetCoorsX()`/`GetCoorsY()` arguments of the CalcCurvePoint call.

Either one drops one early pool, putting the seed at tv1053 and link2 at tv1066 (-32). Both together are still -32, as
are direct `m_vecMoveSpeed` stores for SetMoveSpeed and a direct `m_vehicleType` read. Here the rewrites didn't add up,
so expect them to pay one pool, not one each. #2730 needs about two and stays tagged. Link-pointer locals moved it
further (-96, -356), but the code changed. In `CVehicle::FlyingControl` (#2881) the three `m_fTurnMass` reads written as
the inlined `GetTurnMass()` left the numbers as they were and changed the code. So measure each getter. The reads are
plain code a person would write, so a rewrite that lands needs no tag. Kit: `~/.cache/gtasa-pc/fm/c2t/cc/meas.py` (the
seed and link2 temporaries from the commute lines).
