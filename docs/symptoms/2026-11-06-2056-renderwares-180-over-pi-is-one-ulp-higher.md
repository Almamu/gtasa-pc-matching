# RenderWare's 180 / pi is one unit in the last place higher

Family: data

**Symptom:** `RwMatrixQueryRotate` (`7f2720`) converts radians to degrees with the constant `0x42652ee1` (57.29578), where
cl folds Android's `((RwReal)180) / rwPI` (with `rwPI` the float `3.1415926535f`) to `0x42652ee0`. The SDK's `bamatrix.obj`
has the same `__real@42652ee1`. Correctly rounded, 180 divided by the float pi is `0x42652ee0`, and 180 / pi in double is
`0x42652ee1`, so the original's source or compiler didn't divide by the float `rwPI`.

**Try:** nothing yet; the function is a draft for other reasons. A constant written from the double (`(RwReal)(180.0 /
3.1415926535)`) would give the original's bits.
