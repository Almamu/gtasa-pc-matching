# A merged select's row follows the test's orientation, and cl can choose the orientation

Family: flow

**Symptom:** a function ends in two constant or value returns that clang merges into one select (`it`/`mov`) before a
single `bx lr` or `pop`, and you want to know which way round the `if` was written.

**Try:** look at which return's row the select sits on. Under r15c it takes the row of the return that comes first in
the text, so the test's orientation shows. `CLoadedCarGroup::PickLeastUsedModel` (611e90; measured by epi3 #3571,
landed by epi4 #3576):

- `if (BestUsage > MaxUsage) return -1; return MI;` puts the select on the FIRST return's row;
- `if (BestUsage <= MaxUsage) return MI; return -1;` puts it on the last one, right before the brace. That is what
  libGTASA has (the select on 5249:2, the brace epilogue on 5250:1), and cl gives the same bytes:

```cpp
if (BestUsage <= MaxUsage)
    return MI;
return -1;
```

If the orientation that fits the rows gives cl other bytes, the other orientation can still fit when the second return
is an `else` arm. `CCustomCarEnvMapPipeline::pluginSpecMatStreamGetSizeCB` (5d8dd0, epi2 #3563) has the select on
1469:3, which is a return at depth 2. Android's `if (... == -1) return -1; return sizeof(...);` fits the rows, but cl
gives `sete` for it (6 bytes off). `if (ms_specularMapPluginOffset != -1) return sizeof(...); else return -1;` also puts
the select on a depth-2 return under r15c, and gives cl's bytes. Without the `else`, no form puts the select at depth 2.
The rows don't decide between the two orientations there, so cl's bytes do, and aud5 (#3575) records that
orientation as undetermined, not backed.
