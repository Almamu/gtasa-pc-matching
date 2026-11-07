# Two ifs where Android nests moved a register far away

Family: locals

**Symptom:** a function matches but for one register in an inlined copy at its end: `GenericLoad` (`5d17b0`, #220) loaded
`ms_FileHandle` into `edx` for the last inlined `CloseFile`, where the original has `eax`, though the code around it and the
other copies were the same.

**Try:** look for a nested test that could be two. Android's `if (block > 0) { ReportError(...); if (block - 1 ==
BLOCK_SIMPLE_VARIABLES) simpleVarsCurrent.Extract(versionNum); }` gave the same branches for that test as `if (block > 0)
ReportError(...); if (block == BLOCK_SIMPLE_VARIABLES + 1) ...` (the original's `jle` goes to the `cmp ebx, 1`), but only the
second gave `eax` at the end. `block - 1 == 0` gives `dec ebx; test ebx, ebx` instead of `cmp ebx, 1`.
