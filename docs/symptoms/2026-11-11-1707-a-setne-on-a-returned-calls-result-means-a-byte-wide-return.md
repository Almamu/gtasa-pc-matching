# A `setne` on a returned call's result means the callee returns a byte, not `bool`

Family: types

**Symptom:** a `bool` function ends with `return p->Test(...);`, and the original converts the call's result with
`test al, al; setne al` before returning it, where ours returns `al` as it is (8 bytes off). `? true : false` gives the
`setne` too. Seen in `CConversationForPed::IsPlayerInPositionForConversation` (43ac40), returning
`CPed::PedIsReadyForConversation`'s result (#1709).

**Try:** declare the callee with a byte type that isn't `bool` (`Bool8`). A `bool` function returning a `Bool8` has to
normalise it, which is the `setne`. With `Bool8 CPed::PedIsReadyForConversation(bool)`, as its neighbour
`PedIsInvolvedInConversation` already was, the plain `return` matched, and the callee (a dual function) still matched
under both compilers. The mangled name changes (`_N` to `E` for the return), so rename its row in config/matched and
its alias.
