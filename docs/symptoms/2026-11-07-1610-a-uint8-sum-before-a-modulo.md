# A uint8 sum truncated before a modulo

Family: order

**Symptom:** the original adds to a byte and only then widens it for the signed modulo (`mov dl, bl; add dl, 6; movzx eax,
dl; and eax, 80000007h`), where `iDir = (iDir + 6) % 8` with a `uint8 iDir` widens first (`movzx edx, bl; add edx, 6`)
(`CTaskComplexWander::UpdateDir`, `669da0`). The original's second turn adds 10, not Android's 2, and tests `iDiff <= 3`,
not `< 4`.

**Try:** compound assignments, `iDir += 6; iDir %= 8;` (and `+= 10`). It matched.
