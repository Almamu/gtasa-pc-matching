# cl 13 raises an inline's cost once the caller has grown

Family: calls

**Symptom:** in a very big function a small inline that's inlined at its first sites is called at the later ones,
though nothing about the later sites looks colder.

**What cl 13 does** (measured with `tools/logging-cl.py` on a generated file, `/O2`): 1000 calls in one function of an
inline whose `early` cost is 46 (`size68=50`) were inlined at the first 428 sites at `early=46`; from there `early` jumps
to 70 and rises by one every ~27 sites, and from the 536th site on it's 74, `inlT`, and every later site stays a call.
An inline under `inlS` (`early=12`, `weighted=-1`) was inlined at all 1500 sites, and 120 sites of the first one were
all inlined. So the limit seems to follow how much the caller has grown (here by ~20,000 of `size68`'s units), not a
count of sites, and it's unlikely to matter below the biggest functions (the script command switches,
`CCarAI::UpdateCarAI`). In a function of a few KB, look for another cause of a cheap call the original keeps out of line:
its weight (the `calls` table) or a parameter, as in
[the destructor parameter](2026-11-12-0330-a-class-parameter-with-a-destructor-keeps-a-call-out-of-line.md).
