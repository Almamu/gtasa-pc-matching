# Re-test a tag's count levers together, as two that each still differ alone can match as a pair

Family: tools

**Symptom:** a FAKEMATCH tag holds several levers that only set counts (brackets, which are paren nodes; unused
locals; volatile reads), and a re-test on today's main takes each one out alone, sees it differ, and keeps the tag
whole.

**Try:** take them out in pairs and sets as well (lev, #3652, ~125 variants over 56 issues). In
CShadows::CastShadowEntityXY (7086b0, #2735) the brackets round ForwardTX's and SideTX's right-hand sides, and the pair
round Points[0]'s two sums, each still differ when one pair goes, as crL measured; both pairs gone together match
(a net -4 paren nodes), so the four came off and the other six stay tagged (each alone, all six, and each with the
four: 15 sets, all differ):

```cpp
    const float ForwardTX = ForwardX * pEntity->GetMatrix().GetRight().x + ForwardY * pEntity->GetMatrix().GetRight().y;
    const float SideTX = SideX * pEntity->GetMatrix().GetRight().x + SideY * pEntity->GetMatrix().GetRight().y;
...
    Points[0].x = BaseTX + ForwardTX - SideTX;
    Points[0].y = BaseTY + ForwardTY - SideTY;
```

That's Android's text, and libGTASA's columns for Points[0] show no bracket. The singles alone can also flip with no
edit to the function: RpGeometryCreate's two VC6 volatile reads (#2666, bageomet.c) were needed when rwnat measured
them and matched plain on 2abe17a76, each alone and both, so #2666 closed
([11-21-0117](2026-11-21-0117-a-tags-lever-can-stop-being-needed-after-unrelated-changes-so-remove-it-on-todays-main-before-looking-for-a-stand-in.md)).
The cpp-local levers of the other issues (pads, brackets, locals, helpers, forms) didn't move with the day's merges.
lev's kit is `~/.cache/gtasa-pc/fm/lev/bin/vr.py` (a cpp variant applied to a scratch checkout, whole-file try-func,
restored) and `hb.py` (header variants, a full build.py each).
