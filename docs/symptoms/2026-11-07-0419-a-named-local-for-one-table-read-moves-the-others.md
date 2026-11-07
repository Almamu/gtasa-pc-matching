# Naming one value that's compared and then used moves the spills of its neighbours

Family: locals

**Symptom:** a run of `if (table[i] != -1) x = f(table[i], ...)` spills each table value to a stack slot, and one of them is in
another slot from the original, with the same code otherwise.

**Try:** Hold that value in a named local, with the others left as they are, which takes it out of the sort. In
`CTimeCycle::CalcColoursForPoint` (`5603d0`) the sky-top value went to the slot of the dead `extraSample` and everything after
it to `extraWeather`'s. Android's form put the sky bottom's value in the first. A local for the sky top moved `TimeInt2` as well,
and a local for the sky bottom instead gave the original's frame. Copying `extraSample` to a local in the block is what took its
uses out of the count, so that it sat above `TimeInt2`.
