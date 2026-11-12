# Which side of a comparison a value is on decides the `cmp` operand order

Family: order

**Symptom:** Every test of a chain differs only in `cmp a, b; jge` against the original's `cmp b, a; jle`.

**Try:** Write each comparison the other way round. `CMenuSystem::FillGridWithCarColours` (5820e0) matched with
Android's text once `TempCarCols[cc].red - 15 < temp_col.red` became `temp_col.red > TempCarCols[cc].red - 15` (and the
same for all six tests); Android's text alone was 12 bytes off, and the old draft (a rewritten loop) 315.
