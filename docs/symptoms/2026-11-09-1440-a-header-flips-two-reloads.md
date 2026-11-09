# A header's extra declarations flip which of two reloads comes first

Family: order

**Symptom:** a function that matched stops matching after merging `main`, though nothing it uses changed: two loads from
the stack straight after a call trade places (`mov esi, [esp + 0x34]` / `mov edi, [esp + 0x2c]` against the original's
other order), 4 bytes per block. In `cHandlingDataMgr::LoadHandlingData` (5bd830) the `!` and `$` blocks reload `this`
and their handling pointer after the first `strtok`, and two more `extern UInt16` declarations in `ModelIndices.h`, which
`Init_overlay.cpp` includes and never uses, flipped both. One more extern didn't, two did, and their names didn't matter;
five dummy externs or inline functions added in the `.cpp` itself didn't flip it back.

**Try:** a change to the function's own locals that makes no code. Dropping Android's dead initialiser, `int veh;` for
`int veh = 0;`, put both blocks back with the new header. It isn't stable: with `int veh;` the header from before the merge
flips the `$` block alone. So expect such a function to break again when a header it includes grows, and look for the same
kind of no-code change to the locals then.
