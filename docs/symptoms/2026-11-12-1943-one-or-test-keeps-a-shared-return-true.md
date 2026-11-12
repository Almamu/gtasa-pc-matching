# One `||` test per case keeps the cases jumping to a shared `return true`

Family: flow

**Symptom:** a `bool8` switch whose case groups each end in two tests that return `true`: the original's last test is
`cmp al, 1; je <shared mov al, 1; ret>` with `xor al, al; ret` after it (or `jne <shared false>; mov al, 1; ret`), and
the shared `mov al, 1; ret` is the first case's own `return true`, laid out first. Ours had the shared true at the end
of the function, or (with the cases ending `if (force == n) return true; return false;`) `cmp al, 1; sete al; ret`.
Seen in `CRadar::DisplayThisBlip` (583b40), where 64 combinations of break / return false / turned-round tests per group
had kept the true at the end.

**Try:** two things together. Android's `default: return false;` inside the second (interior) switch, with no
`return false;` after the if/else, so every path returns from inside a switch: that alone brought the first case's
`return true` to the front (82 -> 63 bytes, #2001's default-inside-the-switch again). Then each group's two tests in
one `if ((flag && force < 0) || force == n) return true; return false;` (an `else` before the `return false` is the
same): the `||` gives one target for both tests, so cl jumps to the shared true instead of building a setcc, and it
matched. Each test as its own `if` gives the setcc.
