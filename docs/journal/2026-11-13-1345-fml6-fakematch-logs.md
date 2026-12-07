# 2026-11-13: FAKEMATCH workarounds read off the logging compiler, middle of fmlogA.tsv (fml6)

**Done:** the middle of fmlogA.tsv (fml1 took the top, fml3 the bottom), skipping Almamu's issues from the last day,
pads, static helpers, tools, RenderWare and count-fragile functions. Each workaround was logged with and without it.
- Tags dropped, the workaround being the original's form:
  - sa_modern#677 CdStreamInit: the store in both arms is joined by `merge hoisted` after register allocation; the rt == 1 arm is
    the block pTempBuffer lives through (prio 34 against rt's 36).
  - sa_modern#1730 CRadar::LimitToMap: Android's int-typed `?:` renumbers the converted limit's temporary (tv228 for tv195), whose
    hash sorts the sum ahead of the scale; per-arm int16 conversion (the if/else) keeps tv195.
  - sa_modern#2006 WellBufferMe: the stored and reloaded difference is a common-subexpression temporary (tv194 in `frame refs`),
    which only the subtraction written twice makes.
  - sa_modern#1736 CTaskSimpleFacial::ProcessPed and sa_modern#808 RenderEverythingBarRoads: the `else` keeps the first `return true`
    (`merge tail ... kept jmp@165`); bUnderwater is threaded (`retarget known`) only through constant stores.
  - sa_modern#930 SetupSuspensionLines: the fxch needs a third x87 range (the product's CSE temporary) ahead of the two multipliers.
  - sa_modern#791/#778: unrolled loops store from a zero of their own (new symptom).
  - sa_modern#1120 CastShadowEntityXYZ: an address-taken Xaxis is live with everything in its scope (frame log), so the block is
    the original's scope. sa_modern#635 CCutsceneObject: named matrices (`lea` again, a temporary passes eax) whose destructor runs
    before SetWasPostponed.
  - sa_modern#814 RenderWeaponPedsForPC: two steps in the asm, and cl never copies a mid-function block.
  - sa_modern#871 GenerateHeli: one fstp after the inlined Max's arms join (Android's direct assignment stores in each arm), and z
    has a slot of its own. sa_modern#786: `mov bl, 1` is `= 1` (`++` gives `inc bl`). sa_modern#691: `movzx/dec/jne` is a switch.
    sa_modern#769: the block address has a live range of its own, which only a named pointer gets.
- Natural forms now matching: sa_modern#898 (Android's keyTime local with the product bracketed), sa_modern#1028 (`(-OrientationDiff) *
  10.0f`, the same `mul (paren (neg ...))` as the split statements), sa_modern#1814 (pedToTarget declared and assigned at
  Android's place), sa_modern#915 (Android's y and x, declared for the function), sa_modern#663 (Android's nested ifs on t.z with the
  negated test), sa_modern#1188 (bracket kept; a named increment gives the same code).
- Not fixed: sa_modern#2055 (a named mass local stays a variable, not a paren; new symptom).

**Learned:** symptoms 2026-11-13-1344-*.

**Next:** fmlogA's middle still has sa_modern#1208 (always-true test vs inline weight: try sa_modern#2226's folding range check), sa_modern#957,
sa_modern#1163, sa_modern#973, sa_modern#1503, sa_modern#831, sa_modern#800, sa_modern#795, sa_modern#1273, sa_modern#1233, sa_modern#1223, sa_modern#1261, sa_modern#1157, sa_modern#1075, sa_modern#878, sa_modern#2018, sa_modern#2168 and the RenderWare ones.
