# The switch case laid out last keeps the tail

Family: flow

**Symptom:** a shared tail in a `switch` sits in the first case of the source, with the others jumping to it.

**Try:** That's normal for a `switch` that compiles to a chain, as its blocks come out reversed. Measured on 13.00.9466 with
a small test, at `/O2 /Gy /GX /MT`. `switch (k) { case 1: one(); T; break; case 2: two(); T; break; case 3: three(); T;
break; }` lays out 3, 2, 1, and case 1 falls into the join and keeps T. A jump table's blocks come in source order, so with
`case 7: state = 1; break;` last, nothing with T falls in and all three copies stay.
