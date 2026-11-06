# Two nested ifs, not one `&&`

Family: flow

**Symptom:** the original pushes `esi` on entry, before the first test, and the second test's failure jumps to its own
`pop esi; ret` after the shared one, while cl pushes `esi` only after the first test (whose failure returns with no pop)
and sends the second test's failure to the shared `pop esi; ret`. `RwErrorSet` (#377), written as Android has it:
`if (pluginID == 0 && errorCode == E_RW_NOERROR) { ... } return code;`. The SDK's `baerr.obj` has the game's bytes, so it
looks like the 9044 compiler's register saving, but it isn't only that.

**Try:** write the `&&` as two nested `if`s with the one `return` after them. cl then pushes `esi` on entry and gives
each failure an epilogue, and the function matched. A `return code;` at the end of each `if` also matched; two early
`if (...) return code;` guards didn't.
