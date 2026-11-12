# VC10's differences from Steam point at the source where cl 13's are in the frame

Family: tools

**Symptom:** a rewritten function's draft differs from the compact exe mostly in its stack frame or registers, so cl 13's
diff says little about the source, while `dual.py --nonmatching --diff` shows VC10's differences from a `certain` Steam
pair as a few local spots. Seen in `CRoadBlocks::CreateRoadBlockBetween2Points` (4619c0, Steam 466360): Steam has
`fsubr` of a constant then `fadd` of z where VC10 gave the reverse from our `z = z - BoundBoxMin.x + 0.3f`, and an `or` of byte
0x42c before the `and` of 0x428 where ours had them the other way round.

**Try:** fix those spots first on the VC10 side. Android's `OurMat.GetTranslate().z += 0.3f - BoundBoxMin.x;` and
`bNeverUseSmallerRemovalRange = true` set before `bEngineOn` and `bIsLocked` are cleared gave Steam's bytes there (the
cl 13 original reads 0x42c first too), leaving VC10 different only from the barrier loop on. Check each change with
cl 13 as well: `MIN(NumObjects, 8)`, Android's, made VC10 worse (ours `jl` where Steam has `jle`), so `MIN(8, NumObjects)` stays.
