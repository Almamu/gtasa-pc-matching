# A separate local for one branch's value puts two stack slots back

Family: locals

**Symptom:** a whole function matches except that two floats' slots are swapped throughout one region (`[esp+0x1c]`
and `[esp+0x20]`), in CCamera::Process (52b730): Android's `InterValue` is assigned in four branches, and cl splits it;
the original gives the InterFraction web BetaBefore's slot, ours BetaAfter's. Moving declarations, dropping `= 0.0f`
initialisers and `int ddN = 0; ddN++;` probes (1 to 7) changed nothing.

**Try:** give one branch its own local (`float TargetInterValue = 0.5f - 0.5f * CMaths::Cos(...)` in the two target
branches, Android's `InterValue` left in the source ones): the slots came back (24 differing bytes to 9).
