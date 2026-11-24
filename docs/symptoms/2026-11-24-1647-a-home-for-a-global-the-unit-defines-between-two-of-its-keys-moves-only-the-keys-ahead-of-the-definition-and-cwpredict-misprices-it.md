# A home for a global the unit defines between two of its keys moves only the keys ahead of the definition, and cwpredict misprices it

Family: tools

**Symptom:** a move whose total fits the unit's room still breaks a fragile function whose window is an order between
two keys, not a range. Process_DW_BirdyCam (51b850) keeps only while persistantLampPostPosBirdy's number mod 64 is no
lower than gHandShaker's (`CVector::CVector`, a PCH key, sits at 20 and doesn't move). After #4095 both are at 33.
Camera.h's externs of four globals that Camera.cpp defines broke it, and so did AnimManagerData.h's
ConvertPedNode2BoneTag and a Globals.h include, although cwpredict priced them as uniform shifts.

**Try:** look at where the unit defines the symbol. An extern in a header the unit reads first, for a global the unit
defines later, gives the global its number at the extern. The keys after the definition keep their numbers, since the
extern and the definition together cost what the definition did. The keys between the header and the definition move.
A copy of a declaration in the unit that a home header replaces works the same way, as its number moves earlier
(cmk, #4095; xpr found the extern half on #4086,
[11-24-1405](2026-11-24-1405-two-fragile-functions-whose-keys-move-together-can-want-disjoint-windows-so-write-each-window-as-a-range-of-one-keys-number-and-solve-for-the-payment.md)).
In Camera.cpp, gHandShaker is at Camera.cpp:106, gHCM at Camera.cpp:7506 and persistantLampPostPosBirdy at
Camera.cpp:8163. These moves were measured with il-dump:

| move | in Camera.cpp | gHandShaker | gHCM, persistant |
|---|---|---|---|
| Camera.h externs of gPlayerPedVisible, gbCineyCamMessageDisplayed, gAllowScriptedFixedCameraCollision, gbCineyCamProcessedOnFrame | defined at Camera.cpp:220, 221, 233, 296 | +4 | 0 |
| AnimManagerData.h's ConvertPedNode2BoneTag | its copy at Camera.cpp:7234 | +2 | 0 |
| Globals.h, for gbBigWhiteDebugLightSwitchedOn | its extern at Camera.cpp:428 | +3 | +2 |
| Camera.h externs of gbFirstPersonRunThisFrame, gCurCamColVars, gCurDistForCam | ahead of gHandShaker: an extern each at Camera.cpp:93-94, a definition at 105 | 0 | 0 |

The first three pull gHandShaker away from persistantLampPostPosBirdy, so 51b850 differs whatever the total. They
stay tagged, and only a backed payment between gHandShaker and persistant can pay them. The last costs Camera nothing
but costs EventHandler 4c2610 +3, which takes it out of its 0..27 window.

cwpredict misses both kinds. It showed Camera.h's externs of Camera.cpp's own globals as a uniform +4 on every key
(measured: gHandShaker +4, gHCM 0). It also priced some header externs at 0 that measure +1 in a unit that doesn't
define them: handlingMgr.h's VehicleNames, Automobile.h's TOWTRUCK_HOIST_DOWN_LIMIT and DamageMgr.h's
DAMAGE_THESHOLD. So il-dump each move on the units that matter, before and after:
`tools/il-dump.py src/Game/Core/Camera.cpp --grep 'gHCM@|gHandShaker@|persistantLampPostPosBirdy'`. cmk's
`~/.cache/gtasa-pc/fm/cmk/meas.py` does it for every fragile unit at once.
