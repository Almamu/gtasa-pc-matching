# The nesting of a call decides if it's inlined

Family: calls

**Symptom:** a call where the original inlines, or the reverse, with the function itself the same, and `inline` on it makes
no difference.

**Try:** Look at the call site before the callee: an extra `if`, or a `switch` where it has an `if`, is often what's wrong.
Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. A function of `N` statements `u(x + i);`, defined earlier in
the file, is inlined up to these N: 7 at the top of a function, 6 in an `if` or an `else`, 5 under two `if`s, 3 under three,
10 in a loop, 5 in a case of a 3-case `switch`, 2 in a case of a 6-case one. Marking it `inline` changes none of those.
`/d2inlT<n>` and `/d2inlS<n>` move the limits and are accepted by this `cl`, which makes them good for measuring how near a
call is: `/d2inlT40` takes the top level from 7 to 3 and the loop to 5, and `/d2inlS100` inlines all of them up to 11.
They're diagnostics, not build flags.
