# A switch's cases in the order of the statics they return

Family: flow

**Symptom:** `CVehicle::GetPlaneGunsAutoAimAngle` (`6d3e00`) fails on data, not code: `data at 871e00 differs: 00002041
against 0000c841`, the ten `static const float` auto-aim angles each going to the wrong address. Each case block loads
its own constant (`fld [unk_871e00]`, `fld [unk_871e04]`...), and `try-func.py` pairs the original's labels with ours in
the order the blocks come, so with Android's case order (447 first, the Hunter's 425 second to last) the statics land
one off.

**Try:** the cases in the order the statics are defined (Hunter, Sea Sparrow, Mustang... RC Baron), which is the order
of their values in `.rdata`: it matched, jump table included. The data at the constants' addresses says which case comes
first.
