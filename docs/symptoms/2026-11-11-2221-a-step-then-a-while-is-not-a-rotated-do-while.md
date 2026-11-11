# A step and then a while, not a do-while

Family: loops

**Symptom:** a loop that steps a member and then tests it (`do { m->sel--; } while (!m->active[m->sel] && m->sel >= 0);`)
reloads the object's pointer and the member at the top of every pass in the original, with the step's `dec cl` / store
straight after the reload, where cl keeps the member's address (`add eax, 0x415`) and the value loaded by the test in
registers across the back edge, needs one more callee-saved register (an extra `push edi` before the loop) and is laid
out as a rotated loop.

**Try:** write the first step on its own and then a plain `while` over the same step: `m->sel--; while (cond) m->sel--;`.
`CMenuSystem::InputStandardMenu` (`580800`, #183) matched with both of its direction loops written that way (491 bytes
off as do-whiles, 232 with one changed).
