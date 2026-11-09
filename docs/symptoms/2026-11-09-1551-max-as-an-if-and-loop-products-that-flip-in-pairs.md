# A Max that is an if, and wheel-loop products that flip in pairs

Family: floats

**Symptom:** `fcomp st(1); fnstsw ax; test ah, 5; jp keep` where `CMaths::Max(a, b)` (or the MAX macro) gives `test ah,
41h; je`: the original tests `a < b` and keeps a when equal. In `CAutomobile::HydraulicControl` (6a07a0) the if form
then flipped `m_aWheelRatios[i] * m_fLineLength[i]`'s x87 operands in all four wheel loops; a scoped local for b fixed
two of them, and any one split statement or extra local in a loop fixed or flipped the others two at a time. Source order
of the product, unused locals (1 to 8) and Android's unused locals changed nothing.

**Try:** `{ float fMinJacked = X; if (fJackedUpper < fMinJacked) fJackedUpper = fMinJacked; }`, then probe each loop
with a local for the product. It matched with the local in the fourth loop only (FAKEMATCH #1227).
