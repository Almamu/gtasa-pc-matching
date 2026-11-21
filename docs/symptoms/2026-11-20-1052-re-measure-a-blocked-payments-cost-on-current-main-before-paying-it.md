# Re-measure a blocked payment's cost on current main before paying it

Family: tools

**Symptom:** a header change that libGTASA backs (an enum, a declaration) was left out because it shifted count-fragile
units, and an earlier pass wrote down what it would cost. You're about to pay that cost with backed declarations.

**Try:** measure the cost again on current main first. Include changes since then can move it. pay2/pay3 measured
AESoundManager.h's `AE_SOUND_*` enum as "+59..61 ahead of TheCamera in every unit". On main after #3545 and the realpch
work, pay5 (#3567) found that the enum alone moved only Camera's 51b850: AESoundManager.h now comes after `TheCamera`
in Camera.cpp, so only Camera's group after TheText shifted. The payment needed was +60 in that group, made with 35
DWARF-declared declarations (60 symbols) that no libGTASA unit defines, in Collision.h, garages.h, PostEffects.h,
TaskGoTo.h, Renderer.h, cranes.h, train.h, TaskCar.h, TaskSecondary.h and WaterLevel.h. Then measure every unit the
payment moves:

- sweep uniform shifts with `/FI` pads on top of the move, as count-windows does (`--flags "/D<move> /FI<pad>"`, about
  2 minutes for six units by 62 shifts);
- group the keys with the same delta across candidate declarations (`tab.py`), fit the one exact target (Camera +60),
  and keep the rest inside their windows (carctrl +37 left room for 1 more symbol; Init_overlay +66, EventHandler +13,
  train +7, the others +4).

Before using pay4's per-unit model (`model.py`), check that it still gives KEEP for every unit at base, and measure any
cell it marks UNK. aud5 (#3575) verified all 35 declarations, but found four of them, and the enum's own position,
placed against the DWARF's member order. Those are leads that need a full build and the fragile units.

Rooms written in source comments go stale the same way, with every header change that reaches the unit. aud15
(#3695) found Stats.cpp's note still giving #3676's room ("3 fewer ... 2 more") after #3685 and #3693 had brought it
to 0..0. When a comment gives a window, say which PR it was measured after, as Stats.cpp:49 does on dcbe32250 ("0..0 after
#3693's headers"), so a reader knows to re-measure on a later main.
