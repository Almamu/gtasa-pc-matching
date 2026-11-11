# Removing Android's parentheses, or wrapping one call argument

Family: floats

**Symptom:** two x87 instructions or two stores swapped against an integer instruction next to them (a CRect's left stored
before or after its bottom, `add esp, 8` after a call landing before or after the next `fld`/`fcomp`, a pointer loaded
before or after a sum), in a function whose expressions already look right.

**Try:** both directions, one site at a time. `CMenuManager::DisplaySlider` (576860) matched by dropping Android's
redundant parentheses `(MAX(a, b) + ScreenY) - BarHeight` to `MAX(a, b) + ScreenY - BarHeight` in both rectangles;
`CMenuManager::DrawWindow` (573ee0) by wrapping SetScaleLang's first argument, `(RsGlobal.screenWidth / 640.0f)`;
`CMenuManager::CalculateMapLimits` (573c90) by parenthesising the right-hand sides of its first two assignments (all four
written so). In `CHud::DrawSubtitles` wrapping one whole PrintString argument took 177 differing bytes to 43. A greedy
search that tries, per call argument and per assignment, wrapping it, wrapping each prefix of its +/- chain, and removing
each grouping pair (~4 s a try) found these: `/home/owner/.cache/gtasa-pc/helpers/c181/pg.py` (read it first).
