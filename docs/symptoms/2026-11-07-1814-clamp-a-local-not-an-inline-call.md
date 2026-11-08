# Clamp a local, not an inline call

Family: floats

**Symptom:** a clamp of a value on the x87 stack to [0, 1] is `fld 1.0; fcomp st(1); jnp` (to a `fld 1.0`), then `fld 0.0;
fcomp st(1); test ah, 41h; jne` (to keep the value) in the original, where `MAX(0.0f, MIN(1.0f, CMaths::Abs(x)))` gives an
extra `fld st(0)` and a second `fld 1.0; fcomp st(1)` for the `MIN` the `MAX` expands to twice. Seen in
`CAEVehicleAudioEntity::ProcessMovingParts` (`4fb260`, #137).

**Try:** take the inline call's result into the local first, then clamp the local: `fSpeedAbs = CMaths::Abs(fSpeed);
fSpeedAbs = MAX(0.0f, MIN(1.0f, fSpeedAbs));` matched; on a local, cl folds the `MAX`'s test on the `1.0` arm away. In the
same file `ProcessEngineDamage` (`4fae20`) has the other shape, with the `fld st(0)`, and matched with the call inside:
`MAX(0.0f, MIN(1.0f, CMaths::Abs(vp.fSpeed / maxVelocity)))`. A clamp of a float in memory that the original tests as `fld
x; fcomp 1.0; test ah, 41h` with `1.0` stored over the same slot is `if (x > 1.0f) x = 1.0f;`, not `MIN`, as in
`ProcessDummyRCPlane` and `ProcessDummyRCHeli` (`4fa7c0`, `4faa80`).
