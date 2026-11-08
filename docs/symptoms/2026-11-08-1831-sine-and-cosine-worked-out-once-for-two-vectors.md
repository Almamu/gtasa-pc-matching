# Sine and cosine of one angle worked out once for two vectors

Family: floats

**Symptom:** the original takes `fsin` and `fcos` of an angle once and builds two vectors from them (`Front` and `Up` in
`CCam::Process_Cam_TwoPlayer_Separate_Cars_TopDown`, 513be0, #26), keeping the other value on the x87 stack, where
Android's `CVector(0.0f, CMaths::Cos(a), CMaths::Sin(a))` for the second makes ours spill and work them out again.

**Try:** build the second from the first's components, `Up = CVector(0.0f, -TopDownVec.z, TopDownVec.y)`: that went from
some 80 bytes off to 2.

A dot product only compared, never used again, is the same kind of thing: `RotCamIfInFrontCar` (50a4f0) matched only as
`if (DotProduct(...) > 0.1f)`, with Android's `ForwardResult` local gone; keeping the local swapped the x term's operands.
