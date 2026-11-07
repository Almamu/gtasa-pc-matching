# A loop's break arm written as the else falls into the code after the loop

Family: flow

**Symptom:** inside a `while`, the arm that ends in `break` is laid out right before the code after the loop and falls into
it, and the loop's exit test ends in `jmp` to that code; ours puts the code after the loop straight after the exit test and
the break arm jumps back to it. `GenericSave`'s padding loop (`5d13e0`, #220) did this with `if (pos + diff < N) { pos +=
diff; break; } ...rest of the body...`.

**Try:** invert the test and make the break arm the `else`: `if (pos + diff >= N) { ...rest... } else { pos += diff; break;
}`. That gave the original's layout there.

`CloseFile` (`5d0e30`) in the same file: `return CFileMgr::CloseFile(h) == 0;` gives `neg eax; sbb eax, eax; inc eax`, and
`if (CFileMgr::CloseFile(h) != 0) return false; return true;` the original's `neg eax; sbb al, al; inc al`.
