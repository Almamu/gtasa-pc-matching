# `cmp 5; jb; cmp 6; jbe; cmp 9; jne` is a switch

Family: flow

**Symptom:** the original tests a byte against three values as ranges, `cmp al, 5; jb skip; cmp al, 6; jbe body; cmp al, 9;
jne skip`, with the body after the tests, where an `if (t == 5 || t == 6 || t == 9)` gives three `je`s, and
`(t >= 5 && t <= 6) || t == 9` gives the same three `je`s. Seen in `CPed::PreRenderAfterTest` (`5e65a0`, #23), for the
rain splash's piece types.

**Try:** a `switch` with the three values as one group of labels over the body. It gave the original's compares and
layout, and the 13 bytes the function was short went.
