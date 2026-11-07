# How `10n - 9` was written shows in its lea

Family: flow

**Symptom:** in `FindSplinePathPositionVector`, `ArrayMarker = PointsInPath * 10 - 9` gave `lea eax, [ecx + ecx*4]; lea ecx,
[eax + eax - 9]`, where the original has `lea edx, [ecx + ecx*4 - 5]; lea eax, [edx + edx + 1]`.

**Try:** `(PointsInPath - 1) * 10 + 1`, which matched. Android has `PointsInPath * 10 - 9`, but the same line in the `4` version
is `lea eax, [ecx*4 - 3]`, which `PointsInPath * 4 - 3` gives.

In the same function a `bool` that `cl` threads away is kept when it's compared to `true` in the second half of an `&&`: `if
(TimeBetClosestPoints <= MAX_CUTJUMP_TIME && NotAtEnd == true)` gave the original's `cmp bl, 1`, where Android's two nested
`if`s lost the variable altogether.
