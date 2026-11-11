# A helper the SDK inlined everywhere can be found from another function's twin of it

Family: calls

**Symptom:** a float block in one function is instruction for instruction another function's, but for each product's
operand order: the original loads the channel and multiplies by the scale on the stack (`fld [esp + 18h]` /
`fmul st(2)`), where cl, from the same statements written in the caller, copies the scale and multiplies by memory
(`fld st(1)` / `fmul [esp + 18h]`). Seen in palquant.c's `FindBestCut` (`80ba30`, #380), whose "right side = whole
minus left side" variance is `StatsAdd` (`80b910`) the other way round. The SDK object has no symbol for such a
helper (the nm listing of palquant.obj has `StatsAdd` but nothing for the subtraction), as every call was inlined and
the static dropped.

**Try:** write the block as a `static` function taking pointers, shaped like its twin (`StatsAdd(dst, a, b)` there),
and call it. cl inlined it at `/O2 /G5 /d2inlS100` and `FindBestCut` matched: through the pointers cl orders each
product as the original does, where the same code on the caller's locals didn't (local pointers to them, or the
products written out as `il * left.ac.red`, gave cl's order). The helper's name is a placeholder, as nothing records
it. In the same function the difference `RwRGBARealSub(&d, &ma, &mb)` was in place in the original
(`RwRGBARealSub(&ma, &ma, &mb)`), which gets `StatsAdd`'s 0x20 frame: a separate `d` costs four more slots.
