# A float in .rdata that isn't folded

Family: data

**Symptom:** the original loads a float from its own `.rdata` address, though `__real@` has the same value elsewhere, and doesn't fold it into
the expression around it. A `static float` matches the code, and `try-func.py` then says `data at 0 of .data goes to 872670, in a section that's
the other kind`.

**Try:** `extern const float x;` above the uses, and `const float x = 0.5f;` after them, so they can't see its value and it goes in `.rdata`. Seen
in `CShadowCamera::RasterResample` and `RasterBlur` (FAKEMATCH #792).
