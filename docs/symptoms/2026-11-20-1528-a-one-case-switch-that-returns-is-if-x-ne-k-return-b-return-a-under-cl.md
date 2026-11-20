# A one-case switch that returns is `if (x != K) return b; return a;` under cl

Family: flow

**Symptom:** libGTASA compares a value with one constant at a bare statement column (the `switch` keyword's,
[11-20-1052](2026-11-20-1052-a-switchs-compare-chain-takes-the-switch-statements-column-an-if-chains-the-conditions.md)),
the matching return is one level deeper (a case body), and Android's text has `if (x == K) return a; return b;`,
which is bytes off under cl.

**Try:** write the one-case switch. cl 13 keeps its fall-out order, so it gives the same bytes as ours `if (x != K)
return b; return a;`, where `if (x == K) return a; return b;` swaps the blocks. `FxManager_c::GetParticle` (4a93c0,
fxManager.cpp; nst #3602): the compare is at 911:2 (depth 1, the `switch`'s column: an r15c splice of a switch gives
+2:2, the if forms +2:6 or +2:9) and RemoveHead's return at 915:24 (depth 2). Android's `if (==) return RemoveHead;
return NULL;` is 11 bytes off at +6; this matched:

```cpp
Particle_c *FxManager_c::GetParticle(int8 primType)
{
    switch (primType)
    {
    case FX_PRIM_EMITTER:
        return (Particle_c *)m_emitterParticleList.RemoveHead();
    }

    return NULL;
}
```

Lines 916-923 of the original (eight more lines inside the switch) aren't reproduced; nothing in the rows says what
they held. Switches with more cases behave otherwise: a 2-4 case switch on PC can be a compare chain cl won't give
from a switch ([11-20-1530](2026-11-20-1530-libgtasas-jump-table-for-a-small-switch-is-a-compare-chain-on-pc-that-cl-wont-give-from-a-switch.md)).
