# The frustum planes' closest flags take the sign bit on PC

Family: game

**Symptom:** `RwFrustumPlane`'s `closestX`/`Y`/`Z` are set with `mov edx, [normal.x]` / `sar edx, 1Fh` / `inc dl`, no float
compare, in `CameraBuildPerspClipPlanes` and `CameraBuildParallelClipPlanes` (#359). Android's `rwFrustumPlaneSetClosest`
tests `normal.x < 0.0f`, which differs for `-0.0f`.

**Try:** `(RwUInt8)(1 + (((const RwSplitBits *)&(p)->plane.normal.x)->nInt >> 31))`, as `bacamera.c` defines it.
