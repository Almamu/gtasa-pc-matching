# A clamp spilled to the stack is CMaths::Min/Max, not the macros

Family: floats

**Symptom:** a `Min(1.0f, Max(c, 0.0f))` clamp whose value goes through memory, `fst [esp + n]; fcomp 0.0f; ...; fld [esp + n];
fld 1.0f; fcomp [esp + n]`, in a frame four bytes bigger than the macro version gives (`CSprite::RenderBufferedOneXLUSprite_Rotate_2Colours`,
`70ede0`, `sub esp, 3ch`). Its non-buffered twin `RenderOneXLUSprite_Rotate_2Colours` (`70db60`, `sub esp, 38h`) keeps the value in
`st(0)` instead (`fcom 0.0f`, no pop) and tests `c > 0.0f` a second time on the way out.

**Try:** `CMaths::Min(1.0f, CMaths::Max(c, 0.0f))` for the first, whose inline parameters are what spills, and
`MIN(1.0f, MAX(c, 0.0f))` (`*a-clamp-that-tests-twice-is-min-of-max*`) for the second. Android has
`CMaths::Min(CMaths::Max(c, 0.0f), 1.0f)` in both, which gives neither: the argument order matters too. The same file uses one
in one function and the other in the next.
