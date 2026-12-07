# 2026-11-11: FAKEMATCH cleanups from Android's newer source, sa_modern#673, sa_modern#710, sa_modern#808, sa_modern#832

## Done

- `CColAccel::addCacheCol` (sa_modern#710): `m_bounds = (CBoundingBox)r_colModel;`, as Android has it now.
- `CAnimManager::BlendAnimation` (sa_modern#673): Android's `bool8 blendOut` flag set in nested ifs, with no `goto`.
- `CRenderer::ScanSectorList` (sa_modern#808): Android's `bPriorityEntity = bPrioritySector;` with the `if (bPriorityEntity)`
  after the occlusion test. `RenderEverythingBarRoads`'s `bUnderwater` set from constants stays as it is but untagged,
  under the 2026-11-11 rule, since it reads no worse than Android's.
- `GetListOfComponentsNotUsedByRules` (sa_modern#832): no `rule` local. The rule is read from the mask each time, as Android
  has it now.

## Learned

- Android's source has changed since many of these issues were opened, and some of its new forms match here. It's
  worth comparing an issue's "Android has" line with Android's source now before trying anything else.
