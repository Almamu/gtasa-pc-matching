# Friend declarations count in the symbol buckets

Family: tools

**Symptom:** removing two `friend class X;` lines from a widely included class (CPedIntelligence's
`friend class CTaskComplexStuckInAir; friend class CEventStuckInAir;`, no longer needed for access) flipped
CCam::ProcessArrestCamOne (518500), as adding declarations does. Putting them back made it match again.

**Try:** count friend declarations like any other declaration when a header change flips a count-fragile function
(`helpers/cntfrag/nsweep.py`), and don't drop an unneeded friend line as "cleanup" in a header Camera.cpp, Stats.cpp or
PedGroup.cpp includes without running the full build.
