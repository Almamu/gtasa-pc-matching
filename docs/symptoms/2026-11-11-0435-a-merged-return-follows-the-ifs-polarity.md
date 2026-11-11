# Which copy a shared return merges into follows how the test is written

Family: flow

**Symptom:** the same code but for which of several identical `return f(k);` blocks the others jump to, in a function
of many cases that each end in a return. Seen twice on PC's code:

- `CRadar::GetRadarTraceColour` (584770, #184): case 7, `if (!bFriend) return GetIntColour(0); return GetIntColour(13);`,
  kept its own colour 0 call and jumped to case 2's colour 13, where the original falls into its own colour 13 (which
  case 2 jumps to) and jumps to case 0's colour 0. As `if (bFriend) return GetIntColour(13); return GetIntColour(0);`
  it matched. The draft also had no `default:`; the original's out-of-range jump goes to a bare `ret`, Android's
  `default: return nColourIndex;`, as eax still holds it.
- `gtaTranslateKey` (747820, #335): a switch whose cases each end in `*ck = ...; return true;`, then
  `if (*ck != rsNULL) return true; return false;`. That last `return true` merged with VK_TAB's, the case just before
  it; the original's goes to VK_RETURN's, the second case. As `if (*ck == rsNULL) return false; return true;` it
  matched.

**Try:** when the merge goes to the wrong copy, turn the test round so the other return is the one that falls through
(`if (a) return x; return y;` against `if (!a) return y; return x;`). It's also what decides the `je`/`jne` you see, so
check each `if`'s jump against the original's first.
