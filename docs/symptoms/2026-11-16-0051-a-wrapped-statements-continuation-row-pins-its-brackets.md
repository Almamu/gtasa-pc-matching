# A wrapped statement's continuation row pins its brackets, and a bracket round a bare value is no late temp

Family: operand order

**Symptom:** a FAKEMATCH keeps redundant brackets for C2's late-temp count (#2736: a float bracket in the function walk
is one more late temporary), and `tools/line-diff.py` reports the bracketed statement only as `wrap`, because libGTASA's
row spans two lines, so it never compares the columns. `CCollision::ProcessColModels` (4185c0, #2344): both wheel-offset
statements read 54 and 64 (the radius load and its `*`) on the first line and 8, 42 and 59 (`-`, `-`, `*`) on the
second. That is exactly `fWheelOffsetCalc = pColDataA->m_pDiskArray[i].m_fRadius * pColDataA->m_pDiskArray[i].m_fRadius`
over `- vecTempColPt.y * vecTempColPt.y - vecTempColPt.x * vecTempColPt.x;`, both at 7 tabs: the continuation starts
with its operator at the statement's own depth, and any bracket would move a column. The same block's other lines all
show line-diff `shift` +1, which is that depth, not a bracket.

**Try:** read the raw rows (`../gtasa-android/tools/lines.py <so> <mangled> --cols`, with the instruction under each)
and work out each wrapped line's columns by hand from the DWARF's names. To count candidates first, note that brackets
round a bare local, a member load or a constant (`(-100.0f)`, `(freq)`, a compare side that's one variable) add no late
temporary, and neither do brackets inside a loop whose own unroller or strength-reduction temps are the ones to move
(`CAESoundManager::Service`, 4f0000, #2340: both start-percentage loop forms, alone or with another bracket, left the
order as it was). Only brackets round float arithmetic outside that loop, or round a lone call (#1692's kind), counted.
