# A callee defined above in the file changes the caller's code

Family: calls

**Symptom:** a function that `try-func.py` says matches makes `build.py` end in `doesn't match` once another function of
the same file goes under `#ifdef NONMATCHING`: the whole of the caller differs, with other callee-saved registers pushed.
`CGlass::HasGlassBeenShatteredAtCoors` (71cb70) calls `CGlass::FindWindowSectorList` (71afc0, a draft) without inlining it,
and only matches when that function's body is in the file above it: `try-func.py` compiles the file as it is, the build
without the draft.

**Try:** leave the draft outside `#ifdef NONMATCHING`, still recorded with `--draft`, so it's compiled and not placed, with a
comment saying why. After moving anything into `#ifdef NONMATCHING`, run `build.py` again before trusting a `matches`.
