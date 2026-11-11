# A call written in both arms is merged and its argument load hoisted above the branch

Family: flow

**Symptom:** the original loads a call's argument (`movzx ecx, byte ptr [edi + 20h]`) between a `cmp` and its `jle`,
and the `jle` lands just past that same load in the block it shares with the other path; cl puts the load after the
jump and the jump on the load. Seen in `_rwD3D9RasterConvertToNonPalettized` (4cd250, #93, d3d9raster.c), 6 bytes
off with `if (depth > 16 && Check(A8R8G8B8)) format = 8888; else format = Check(A4R4G4B4) ? 4444 : 1555;`.

**Try:** an if of its own for the first test, with the shared fallback written in both arms:
`if (depth > 16) { if (Check(A8R8G8B8)) format = 8888; else format = Check(A4R4G4B4) ? ... ; } else format =
Check(A4R4G4B4) ? ... ;`. cl merges the two identical tails into one block and hoists the argument load both paths
need above the jump, as the original has it. If/else in place of the `?:` and `!= FALSE` didn't.
