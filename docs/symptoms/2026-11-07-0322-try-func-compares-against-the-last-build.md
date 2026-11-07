# After a failed build, try-func reads an accepted function as matching

Family: tools

**Symptom:** `build.py` says `doesn't match`, with a few bytes inside a function that's already accepted, and `try-func.py` on that
function says `matches`. `SurfaceInfos_c::LoadAdhesiveLimits` did this after a change to a header.

**Try:** believe the build, and test such a function with the build, not `try-func.py`: for an accepted function it compares against the
`gta_sa.exe` that failed, which holds the same wrong bytes. Disassemble the executable at the offset the build prints. A header's
change alone can move an accepted function, so `--all` passing isn't enough, as the hard rules say.
