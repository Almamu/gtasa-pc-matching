# A draft that others inline stays out of the #ifdef

Family: tools

**Symptom:** functions that matched stop matching once a small function in their file goes in `#ifdef NONMATCHING`, as they now call
it where the original inlines it.

**Try:** leave that function's definition in the file with no `#ifdef`, and still record it with `--draft`. It isn't linked in the
matching build, and the other functions go on inlining it. `Interior_c::GetTileStatus` is one, inlined by `GetRandomTile`, `AddPickups` and others.
