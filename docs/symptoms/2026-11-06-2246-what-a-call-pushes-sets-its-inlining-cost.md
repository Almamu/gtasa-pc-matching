# What a call pushes sets its inlining cost

Family: calls

**Symptom:** a helper with more calls in it is inlined where one with fewer isn't.

**Try:** Count what's pushed, not the calls. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. Most copies
inlined at the top of a function, in an `if`, under two `if`s, in a loop and in a case of a 6-case `switch`: 15, 13, 10, 20,
5 for `v();`, 11, 9, 7, 15, 3 for `u(x);`, 7, 6, 5, 10, 2 for `u(x + i);`, and 6, 5, 4, 8, 1 for `u(g);` with a global.
Statements with no call don't add up the same way: 40 of `g += x;` were still inlined everywhere. With `/d2inlS0`, `u(x + i)`
needed `/d2inlT77` for 8 and `/d2inlT95` for 10, or 9 for each plus a few.
