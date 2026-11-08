# A float constant one ulp under a round value can be a product of two

Family: data

**Symptom:** the comparison fails on a constant that is one ulp off the round value the code obviously means: `0x3efae147`
where `0.49f` is `0x3efae148`, and the precomputed `0.49f / 640` one ulp off with it, in `CMenuManager::PrintBrief`'s
`CFont::SetScaleLang(StretchX(...), StretchY(0.7f))` (`576320`, #181).

**Try:** look for a product of the function's other constants rounded in float: `0.7f * 0.7f` is `0x3efae147`, and
`StretchX(0.7f * 0.7f)` matched. A quick `struct.pack('f', ...)` check of candidate products finds it.
