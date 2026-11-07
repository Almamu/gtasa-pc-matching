# A compound multiply is reordered where the written-out product isn't

Family: floats

**Symptom:** `pResult->x *= recipZ * RsGlobal.screenWidth;` comes out as `fild width; fmul [x]; fmul st(1)`, where the original
has `fild width; fmul st(1); fmul [x]`, in `CSprite::CalcScreenCoors` (`70ce30`). Writing the line as
`pResult->x = recipZ * RsGlobal.screenWidth * pResult->x`, `pResult->x * recipZ * RsGlobal.screenWidth` or
`RsGlobal.screenWidth * recipZ * pResult->x` changed nothing, and the identical `y` line after it matched as `*=`.

**Try:** `pResult->x = pResult->x * (recipZ * RsGlobal.screenWidth);`. That fixed `x` and turned `y` wrong, so `y` took the
same form, and then both matched. As with the parenthesised division (`*cl-divides-before-multiplying-a-constant*`), only the
first of two same-shaped statements may show it.
