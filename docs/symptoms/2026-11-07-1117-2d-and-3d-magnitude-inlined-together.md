# A 2D and a 3D magnitude inlined side by side

Family: floats

**Symptom:** a loop that picks `Diff.Magnitude2DSqr()` or `Diff.MagnitudeSqr()` (or `Magnitude2D()` / `Magnitude()`) by a
`Dist2D` flag differs only in how the 3D one sums its squares: the original has `fld st(2); fmulp st(3); fld st(0);
fmul st(1); faddp st(3); fld st(1); fmul st(2); faddp st(3)`, and the two inlines together give `fld st(0); fmul st(1);
fld st(3); fmul st(4); faddp st(1); ...`. Seen in `CWorld::FindObjectsInRangeSectorList` (`563500`),
`FindObjectsOfTypeInRangeSectorList` (`5635c0`) and `FindNearestObjectOfTypeSectorList` (`565450`). A ternary and
`DotProduct(Diff, Diff)` don't change it.

**Try:** write one of the two out and keep the other inline: `Diff.x * Diff.x + Diff.y * Diff.y` (or
`CMaths::Sqrt(...)` of it) for the 2D one with `Diff.MagnitudeSqr()` matched all three, and so did the 2D inline with the
3D sum written out in any order. It's a FAKEMATCH (#949), the same family as #891. `FindObjectsKindaCollidingSectorList`
(`565000`), with `GetBoundCentre()` for the position, matched with both inlines as Android has them.
