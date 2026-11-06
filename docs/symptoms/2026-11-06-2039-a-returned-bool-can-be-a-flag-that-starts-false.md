# A returned bool can be a flag that starts false

Family: flow

**Symptom:** a function returning a float comparison matches but for its end. The original sets a register to zero early,
before any of the work (`xor dl, dl` after the first `fsub`), then has `mov al, 1`, the test, `je` past a `mov al, dl` and one
`ret`. Ours, from `return d.MagnitudeSqr() < r * r;`, has two returns, `mov eax, 1 / ret 4` and `xor eax, eax / ret 4`.
`CColSphere::IntersectSphere` (`410090`) did this with Android's source, and so did `bool hit = d.MagnitudeSqr() < r * r;
return hit;`, the `?:` form and `if (...) return true; return false;`. `IntersectPoint` in the same file has the two returns
in the original, and matched with Android's `return`.

**Try:** a flag that starts `false` and that the test sets: `bool bIntersects = false; ... if (d.MagnitudeSqr() < r * r)
bIntersects = true; return bIntersects;`. Declared after the vector, it came out with the zero in `cl`, set late; declared
first or just before the radius, `dl` and set early, which matched.
