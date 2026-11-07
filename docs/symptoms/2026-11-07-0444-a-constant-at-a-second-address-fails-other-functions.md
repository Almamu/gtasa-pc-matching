# A literal that goes to its own address fails `--all` on some other function

Family: data

**Symptom:** `build.py` ends in `matches` and the function is accepted, but `try-func.py --all` ends in a few failures, with
`__real@3f000000 goes to 863e6c, and to 858b8c from another function`. `--all` prints only those lines, as `DIFFERS` there is also
what a draft says.

**Try:** Find which function reads the other address, and make that constant a variable with the literal's value, declared
`extern const` before the function and defined after it, or `cl` folds it. `CStats::UpdateStatsWhenDriving` (`55cac0`) has its
0.2, 0.5, 0.8 and 1.5 in a block of their own at `863e68`, where everything else in the game shares one copy of each.
