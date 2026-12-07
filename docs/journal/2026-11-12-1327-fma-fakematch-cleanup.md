# FAKEMATCH cleanup, list A (fma)

Cheap check (Android's form, then a handful of natural variants) on the FAKEMATCH issues of list A outside units that
open PRs touch. Resolved: sa_modern#1897 (`pVehicle->GetMatrix()` in each case instead of block-scoped matrix references; the
allocating getter matches), sa_modern#1166 (the four rectangle products bracketed instead of one `(float)` cast; listing
identical), sa_modern#410 (Android's SetCursor with the quotient bracketed), sa_modern#800/#687 shininess locals (GetfShininess's product
bracketed in the header; the other sa_modern#800/#687 workarounds stay), sa_modern#907 (plain DotProduct once sa_modern#1988's bracketed DotProduct
was on main).

Tried without a natural match (details on each issue): sa_modern#1878, sa_modern#1807, sa_modern#1803 (QuadTree, skidmarks, osw), sa_modern#1790, sa_modern#1746,
sa_modern#1273, sa_modern#1196, sa_modern#1120, sa_modern#1082, sa_modern#1058, sa_modern#868, sa_modern#532, sa_modern#1587, sa_modern#1261, sa_modern#1153, sa_modern#534, sa_modern#663, sa_modern#586, sa_modern#1212, sa_modern#791, sa_modern#1691 (pipeline part),
sa_modern#1684, sa_modern#1712. Several x87 term-order ties (sa_modern#1587, sa_modern#1261, sa_modern#1153) don't move with the valued-locals probe, parentheses
search or sa_modern#1988's header. sa_modern#534 and sa_modern#586 match with a plainer local (`return (Heading * 180.0f / PI);`,
`float fAngle = m_fAngle + m_fAngVel;`) but still need the local, so they stay tagged.
