# A counter stepped in two blocks keeps its walking pointers apart and its count up

Family: loops

**Symptom:** the original walks two or three same-stride pointers into one array of structs, set up with `lea`s ahead
of the loop and stepped at the latch from one stride temporary (`mov eax, 5Ch; add edx, eax; add ecx, eax; add esi,
eax`), and keeps the index counting up against a limit read again from its slot (`inc ebx; mov eax, ebx; cmp eax,
[n]; jl`), where ours merges them into one pointer (displacements or `lea`s off it) and counts the trip down (`dec`).
See [11-17-1405](2026-11-17-1405-the-walking-pointer-pair-flag-is-the-latch-copys-last-use-mark.md) and
[11-17-1500](2026-11-17-1500-walking-pointers-are-marked-by-the-liveness-before-the-second-pairing.md) for the pairing
flag behind the merge.

**Form that gives the original's:** a `while` whose counter is stepped twice, once in a `continue` arm and once at
the end of the body, instead of once at the top or in a `for`:

```cpp
TriIdx = 0;
while (TriIdx < numTriPlants)
{
    PPTriPlant *pCurrTriPlant = &triPlants[TriIdx];
    const CVector *v1 = &pCurrTriPlant->V1; // v2, v3 likewise
    ...
    if (dist > farFadeLimit)
    {
        TriIdx++;
        continue;
    }
    ...
    TriIdx++;
}
```

On 5dad00 (CGrassRenderer::DrawTriPlants) this took the draft from 79 to 3 masked instructions: three pointers, the
original's prologue (TriIdx's 0 stored in its slot ahead of the `jle`) and its loop end, with no escaped limit. The
second step has to be the last statement of the body: moving it to before the inner loop (75) or right after the far
test (104) loses it. Not yet checked with the pairing hooks, so which part of the merge the second step defeats (the
latch copy's mark or the counter's rewrite) is open.
