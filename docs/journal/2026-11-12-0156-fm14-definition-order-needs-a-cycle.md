# fm14: the definition-order lever only works inside a call cycle

## Done

- Nothing closed. Docs only: what limits fm13's definition-order lever, and notes on the issues it was tried on.

## Learned

- docs/symptoms/2026-11-12-0146: cl compiles a callee before its caller whatever the order in the file, so a callee
  defined further down is still scored by its compiled cost. Only inside a call cycle is one of them scored uncompiled
  (`cost78=0`), and the definition order picks which. A three-function test shows both in one file; sa_modern#1685's pair call
  each other, which is why moving the definition worked there. docs/symptoms/2026-11-12-0102 now points at it.

## Tried, not closed (comments on each issue)

- sa_modern#702 (`COctTree::empty`): a cycle (empty -> RemoveChildren -> delete -> ~COctTree -> empty), scored `cost78=0 go=1`,
  but cl still calls RemoveChildren, in five definition orders.
- sa_modern#837 (`D3D9RenderPreLit`): no cycle, so NotLit keeps `cost78=82` (weighted 77 against inlT 74) defined on either
  side; five NotLit body forms and `inline` give the same cost.
- sa_modern#765 (`CWeather::Update`): four body forms of `sub_72A460` and `IsExtraSunny` with Android's un-negated if/else, all
  31 bytes off at +5cd. The Foggyness block's direct `||` gets the original's layout where a single compare doesn't.
- Retried on current main, after sa_modern#1886's Camera.h change, all as before: sa_modern#1590 (2 bytes), sa_modern#1640 (4), sa_modern#1153 (4), sa_modern#1092
  (8), sa_modern#1713 (8), sa_modern#1878 (15), and sa_modern#1763, sa_modern#1776 and sa_modern#1782 (still differ).
- sa_modern#1525 (zyqvolt's, not touched): `sub_710ba0` is a search that doesn't call back into ListEntities, so the lever doesn't
  fit it, which matches the issue's own note that both orders inline it.

## Next

- sa_modern#837: no plain call of NotLit from PreLit inlines under cl 13, so the original's PreLit probably had the draw block
  written out (or a macro); the call site's weight is what to look at if not.
