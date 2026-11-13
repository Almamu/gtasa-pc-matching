# A range that isn't coloured yet adds its preferences to the scores of the ranges it interferes with

Family: locals

**Symptom:** a parameter takes `edi` (or `esi`) in a function with an inline `memcpy`, where the original keeps it in
`ebx` or `ebp` and pushes `edi` only round the `rep movs`. In the allocator's log its `pick` line has `edi=0` at a tie
with `ebx=0 ebp=0`, and `esi=1`. `CCustomCarEnvMapPipeline::pluginEnvAtmCopyConstructorCB` (5d9780) and
`pluginEnvMatCopyConstructorCB` (5d9600), both still drafts: `offsetInObject` in `edi`.

**Try:** read the scores as counts of other ranges' wishes. A `prefer:` entry on a range that hasn't been coloured
yet adds its weight (1 for one copy to or from that register) to that register's score in the `pick` of each range
it interferes with, on top of taking it off the range's own score: `esi=1` there is `pSrcData`, which prefers `esi`
for the `rep movs` and is coloured later. `pDstData` prefers `edi` and `eax` the same way, but it's coloured first (42
against 26), so by the time `offsetInObject` is picked nothing asks for `edi` and the tie goes to it. So two things
keep a range out of `edi`: being live across the copy (a probe store of the parameter after the `memcpy` gives `free:
ebx ebp` and the original's registers, which is how to tell), or being picked while the range that wants `edi` is
still waiting. Writing the `memcpy` in both arms of the destination's test splits `pDstData` into two ranges (28 and
18), the second is still waiting when the parameter is picked (`esi=2 edi=1 ebx=0`), and both parameters get the
original's registers; but that second range then takes `edi` itself, its copy has no `mov edi, eax`, and the two
copies don't merge, so it isn't the original's form. Not found for either function.
