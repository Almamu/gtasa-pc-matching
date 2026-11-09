# An initialiser that only calls atexit with an empty destructor has no stable key

Family: tools

**Symptom:** `try-func.py src/<unit>` lists a global's initialiser and its `atexit` function as `_$E1`/`_$E2` rather than by
key, and the asm's initialiser is just `push offset nullsub_N; call _atexit; pop ecx; ret`, with `nullsub_N` a bare `ret`.
`cl` folds an inline constructor that only stores constants into the zero-filled `.bss` (CPointRoute's `m_iRouteSize(0)`
for `CTaskComplexFollowPointRoute::ms_pointRoute`, `852850`), so the initialiser has no data reference left, and the
empty inline destructor it registers has none either, so neither `_$E[...]` nor `_$Ed[...]` can name them. Six of #383's
are like this: `852850`, `854c70`, `854c80`, `854da0`, `854db0` and `855fc0`, with their `.text$yd` `ret`s.

**Try:** leave them in asm: `_$E<n>` would break as soon as a header gains an initialiser. Where the destructor does
something, the key works through it: PedAttractor's two `std::vector`s (`850f50`, `850f60`) also fold their constructor
away, but their `atexit` functions free the storage, so `_$E[?ms_tasks@CPedAttractor@@...]` finds them.
