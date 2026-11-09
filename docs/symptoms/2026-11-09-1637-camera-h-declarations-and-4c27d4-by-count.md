# Camera.h declarations flip 4c27d4 by their count

Family: tools

**Symptom:** the full build differs by 4 bytes at `4c27d4` (`CEventHandler::ComputePotentialPedCollideResponse`, the
fragile function in the brief) after adding member function declarations to `CCam` in `Camera.h`, with no other change.

**Try:** count them. Tested with `try-func` against the original (`deps/compact/gta_sa_compact.exe` copied over
`build/gta_sa.exe`): one new declaration matched, two and three flipped `4c27d4`, four, five and six matched again. So add
the other declarations Android has for the class (the ones you'll want soon anyway) until the count lands on a matching
one, and run the full `build.py` after.
