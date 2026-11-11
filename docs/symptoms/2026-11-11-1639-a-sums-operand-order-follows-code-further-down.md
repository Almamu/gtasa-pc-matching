# A sum's operand order that follows code further down the function

Family: floats

**Symptom:** a single `fld [a]; fadd [b]` comes out as `fld [b]; fadd [a]` early in a big function, and no spelling of
that sum (operand order, parentheses, locals, dummy locals) changes it.

**Try:** find what decides it by deleting blocks further down and watching only that instruction (helper
`/home/owner/.cache/gtasa-pc/helpers/c181/bis.py`). In `CMenuManager::AdditionalOptionInput` (5773d0, 4 bytes off) the
inlined CalculateMapLimits' right-hand sum flips only when both unrolled `strcpy` loops of the blip menu, near the end of
the function, are deleted; neither alone, nor any other block, does it. So the original has less of something there than
the draft; what, is still open (index types, scope, memcpy and parentheses didn't do it).
