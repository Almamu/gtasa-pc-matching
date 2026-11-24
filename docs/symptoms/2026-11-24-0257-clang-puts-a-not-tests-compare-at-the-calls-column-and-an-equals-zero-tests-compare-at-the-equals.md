# clang puts a `!` test's compare at the call's column, and an `== 0` test's compare at the `==`

Family: flow

**Symptom:** a test of a call's result against zero, such as `strncmp`, is written `if (!f(...))` in ours and could as
well be `if (f(...) == 0)`. cl 13 gives both the same bytes, and the rows of an r15c splice differ only in columns.

**Try:** read the compare's row. clang puts a `!` test's compare at the call's column and the call one column right
of the `!`. An `== 0` test puts the call at the condition's start and the compare (and a select built on it) at the
`==`. `cHandlingDataMgr::FindExactWord` (6f4f30) has, 12 lines in, the `strncmp` call at 291:7 and `cmp r0, #0x0` with
the `it eq; moveq r1, #0x1` select at 291:39 (re-read). That is the `==` of `\t\tif (strncmp(szLine, szKeyword, len)
== 0)` exactly: the call at :7 and the 31-character call ending at :37. A `!` form puts the call at :8 and the compare
with it. Written `if(!`, the call is at :7, but the compare goes to :6. aud39 (#4002) changed the line
(handlingMgr.cpp:59). The exact splice gives 148/148 bytes and the same lists, and every row on that line now matches.

Pair the rows by code offset, as for operand order
([11-24-0257](2026-11-24-0257-pair-a-lines-rows-by-code-offset-an-inversion-is-operand-order-and-an-operator-nearer-the-start-than-the-left-operands-shortest-spelling-puts-the-operands-the-other-way-round.md)):
the compare's column is the evidence, and the call's column alone can't tell `!f(` from a spacing difference.
