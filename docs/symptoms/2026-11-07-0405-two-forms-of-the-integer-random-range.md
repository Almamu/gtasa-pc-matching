# Two forms of the integer GetRandomNumberInRange

Family: calls

**Symptom:** `max - min` worked out as an integer, `fimul`, `__ftol2`, then `add eax, min`, where `General.h`'s
`CGeneral::GetRandomNumberInRange(int32, int32)` gives `fmul` by `min - max` and `min - ftol`. In `CClouds::VolumetricClouds_Create`
(`715f40`) the alpha line needs `General.h`'s form (`36 - ftol(num * -92)`), and the position lines next to it need the other.
The out-of-line copy at `407180` (labels `random` and `_ZN8CGeneral22GetRandomNumberInRangeEii`) has the second, Android's
`min + (int32)(num * (max - min))`.

**Try:** written out as an expression, cl folds `max - min` of `-shift` and `shift` to `lea edx, [ebp + ebp]`. A block with
`Int32 min`, `Int32 max` and `float num` locals per call matched, marked FAKEMATCH. Which form `CGeneral` really has, and where
the other comes from, is open.
