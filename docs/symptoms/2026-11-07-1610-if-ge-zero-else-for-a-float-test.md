# `if (r >= 0) A; else B;` is a different float test from `if (r < 0) B; A;`

Family: flow

**Symptom:** the original tests a float result with `fcomp [0.0]; test ah, 1; jne` and falls through to the common call,
where Android's `if (r < 0.0f) { ... return; } SetMoveRatio(r);` gives `test ah, 5; jp` the other way round
(`CTaskComplexFollowPointRoute::ControlSubTask`, `66e860`). In the same function the original's `if (type ==
GO_TO_POINT_FINE) A; else { B; return; }` was `if (type != GO_TO_POINT_FINE) { B; return; } A;`.

**Try:** `if (r >= 0.0f) A; else { ...; return ...; }`, and the inverted test with its return first. Both matched there and
in `CTaskComplexFollowNodeRoute::ControlSubTask` (`671ab0`).

The same in `CTaskSimpleSlideToCoord::ProcessPed` (`66c4e0`, #52 part 5), with a squared distance against a squared
static: Android's `if (f2 < acc * acc) { zero } else { steer }` gave `test ah, 5; jp`, and `if (f2 >= acc * acc) { steer }
else { zero }` gave the original's `test ah, 1; jne` with the zeroing block last.
