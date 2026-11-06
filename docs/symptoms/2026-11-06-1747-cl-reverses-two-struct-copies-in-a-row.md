# cl reverses two struct copies in a row

Family: order

**Symptom:** two 12-byte struct copies from the same source pointer, one after the other, come out in the other order:
`sector->boundingBox.sup = bbox->sup; sector->boundingBox.inf = bbox->inf;` copies `inf` first, and caches `&bbox->sup` in a
stack slot for the next pair.

**Try:** write them the other way round. In `RpWorldCreate` (#343), Android's `inf` then `sup` gives the original's `sup`
first, with `lea ecx, [eax + 0Ch]` worked out again for each copy.
