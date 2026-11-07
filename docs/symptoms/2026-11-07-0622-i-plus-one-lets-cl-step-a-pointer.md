# `[i + 1]` where Android has `[i | 1]` lets cl step a pointer

Family: loops

**Symptom:** a loop over pairs (`for (i = 0; i < n; i += 2)`) reads `a[i]` and `a[i | 1]`; the original steps a pointer by 8
and reads `[eax]` and `[eax + 4]`, where cl computes `or ecx, 1` and `[eax + 4*ecx]` each time.

**Try:** `a[i + 1]`. `_rpTriStripTunnelCheckStrips` (`75bb80`, #346) then matched byte for byte, with
`RpTriStripPolygonFollowStrip` inlined as in the SDK's object.
