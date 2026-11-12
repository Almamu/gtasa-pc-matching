# FAKEMATCH cleanup, game code (fmd, bottom of fmB.tsv)

Worked fmB.tsv from the bottom (454) up to 719, where the other agent's claims start. Cheap check first (Android's form on
current main), then ~20 minutes on the close ones.

Closed: #491 (RecvBytes: an error returns `received`, a closed connection breaks), #537 (Kitchen_FurnishEdges: Android's
form matches now), #589 (CAEAudioUtility::GetRandomNumberInRange calls CGeneral's, as Android), #629 (a found flag in place
of the goto; symptom file), #647 (BreakObject_c::Init: `GetMatrix()` matches now), #664 (index set just before the loop).
Half: #619 (FillZonesWithGangColours matches as Android writes it, with its ten-gang loop and the filter; CreateZone's
unsigned compares remain).

Leads left on the issues: #454's IntersectRay matches with `const CVector &vp = v - p;` (the temporary decides the sum
order); #524 matches with `else if (m_status < 50)`; #583's RegisterOne matches with one `Length` reused for both
normalisations. Each was left open because it swaps one workaround for another.
