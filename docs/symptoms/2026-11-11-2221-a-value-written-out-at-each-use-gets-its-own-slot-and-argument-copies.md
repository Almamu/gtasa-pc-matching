# A value written out at each use, not kept in a local, gets its own slot and copies for an inline's arguments

Family: locals

**Symptom:** a float the function uses several times (`barEnd`, `right`) is stored once to a stack slot in the
original, which compares the inlined `CMaths::Min` against a second copy (`fst [esp]`, `fstp [esp + 4]`, then
`fcom [esp + 4]`) and later loads both again for each new `Min` (`fld right; fld barEnd; fst tmp; fcomp st(1)`). With
the values in named locals cl stores them with `fstp` and compares against the local's home, `fcomp [right]` / `jmp`, and
the frame differs from there on.

**Try:** drop the locals and write the expression at each use (`CMaths::Min(x + (value * 0.01f) * w, x + w)` each time,
`x + w` and `y + h` likewise): cl shares the common subexpressions in slots of their own and copies them into the
inline's parameters as the original does. `CSprite2d::DrawBarChart` (`728640`, #312) went from 79 differing instructions
to a match (a `#define` of the bar's end, with outer brackets, gives the same bytes). Its parentheses
round `value * 0.01f` are what put the multiply in the original's order.
