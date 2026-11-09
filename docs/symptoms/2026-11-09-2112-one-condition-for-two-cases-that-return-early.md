# One condition for two cases that would return early

Family: flow

**Symptom:** a function that sets a flag unless one of two cases holds puts the first case's `ret` straight after its
test, and the shared store last. `SetIfCollisionIsRequiredReducedBB` (`410470`, #5), with Android's
`if (area) { if (!interior) return; } else if (interior) return; required = true;` or the same with the stores in the
branches: both give cl's own layout, with the returns at the end.

**Try:** one condition, `if (area != 0 && interior || area == 0 && !interior) required = true;`, which matched.
