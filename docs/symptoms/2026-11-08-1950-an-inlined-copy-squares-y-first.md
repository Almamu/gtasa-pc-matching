# An inlined copy of a matching function orders its x87 loads differently

Family: floats

**Symptom:** a small function that matches on its own (here `CRadar::LimitRadarPoint`) is inlined in the original, and
its copy there squares `x` before `y` for `Magnitude()` and keeps the reciprocal on the x87 stack after scaling `y` (`fld
[y]; fmul st(1)`, with one `fstp st(0)` where the two paths meet). Ours squares `y` first and scales `y` with `fmul [y]`.
Seen in `CRadar::DrawBlips` (`588050`, #184), in the "you are here" sprite and the players' arrows.

**Try:** nothing found yet. Writing the function as Android does (`radarPt /= dist`), with `1.0f / dist` first, or with
the squares in the other order gives the same inlined code (and still matches on its own), so the order seems to come from
the code around it.
