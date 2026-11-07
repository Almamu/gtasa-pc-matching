# A compound multiply loads its target before the factor it multiplies by

Family: floats

**Symptom:** `fild w; fmul [x]; fmul st(1)` where the original has `fild w; fmul st(1); fmul [x]`: the original works out
`recipZ * width` first and multiplies the coordinate by it last. Seen in occlusion.cpp's two `CalcScreenCoors`, from
Android's `pResult->x *= recipZ * RsGlobal.screenWidth;`. Changing only the `x` line moves the difference to the `y` line.

**Try:** spell both lines out, `pResult->x = pResult->x * (recipZ * RsGlobal.screenWidth);` and the same for `y`. Both
functions matched (#308). `x * recipZ * w`, `recipZ * w * x` and `w * recipZ * x` don't.
