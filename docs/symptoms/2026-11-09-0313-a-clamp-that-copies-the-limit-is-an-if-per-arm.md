# A two-step clamp whose limit is copied as an integer is an if with an arm per case

Family: flow

**Symptom:** after a `MIN` on the FPU, the original compares the value with the limit, and in the limit's arm loads the
limit again, compares it with `radius` and copies it into `radius` through a register (`mov ecx, [edx+4]; mov
[esp+3Ch], ecx`), while the other arm compares and stores the value (`fstp`). Two such clamps share the value's arm
(tail-merged). Ours, from `v = MIN(max, v); radius = MIN(v, radius);` or the same with ifs, `CMaths::Min` or nested
`MIN`, compares once after the join. Seen in CCamera::CameraColDetAndReact (520190).

**Try:** write each case in its own arm: `if (v > max) { if (max < radius) radius = max; } else if (v < radius) radius =
v;`, in both clamps. In the same function, `radius = MIN(radius, max)` compares the other way round from the original's
`if (radius > max) radius = max;` (`test ah, 5; jnp` against `test ah, 41h; jne`): cl keeps the source's comparison, so
write the if, and likewise `if (radius < thin) radius = thin;` for a `MAX`. A `< 10` on a byte enum came out as `cmp bl,
0Ah; jae` where the original has `cmp bl, 9; ja`: write `<= 9`.
