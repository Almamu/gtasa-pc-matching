# jnp after test ah, 41h is a <= that skips the body

Family: floats

**Symptom:** `CStreaming::DeleteRwObjectsAfterDeath` had two bytes off: `test ah, 41h` then `jne` here and `jnp` in the original.
Android has `if (a > 3.0f && b > 3.0f)`, which is what gives `jne`.

`jnp` is taken when exactly one of C0 and C3 is set, so on less or equal, and it isn't taken when unordered. So the branch that
skips the body tests `<=`, which isn't the same as `>` for a NaN.

**Try:** write the opposite test: `if (a <= 3.0f || b <= 3.0f) continue;` matched.

Seen again in `CAEVehicleAudioEntity::ProcessVehicleSkidding` (`4f8f10`, #137) on each wheel's count, where Android has
`if (pWheelState[i] != WS_ROLLING && pWheelCounts[i] > 0.0f) { ... }`: `if (pWheelState[i] == WS_ROLLING ||
pWheelCounts[i] <= 0.0f) continue;` matched.
