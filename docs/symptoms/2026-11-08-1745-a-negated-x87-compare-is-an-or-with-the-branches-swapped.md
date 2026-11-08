# A negated x87 compare is an `||` with the branches swapped

Family: flow

**Symptom:** the original tests `fcomp; test ah, 41h; jnp <else>` and `fcomp; test ah, 5; jnp <else>` (or `test ah, 1;
je`, `test ah, 41h; je`) where ours, from `if (a > b && c < d && flag) {X} else {Y}`, has `jne`/`jp`: the original's
tests treat unordered values the other way, and on a closer look `c < d` takes the other branch. Seen in the four axis
blocks of `CMenuManager::AdditionalOptionInput` (`5773d0`, #181).

**Try:** the negated condition with the branches swapped: `if (a <= b || c < d || !flag) {Y} else {X}`. cl still lays out
X first (the jumps go to Y), and the compares come out as the original's. Read which branch each compare really selects
from the flags before choosing: here the map scrolls once the cursor is at the centre (`x >= 320`), not before.
