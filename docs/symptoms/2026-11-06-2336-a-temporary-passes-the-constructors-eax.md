# A temporary passes the constructor's eax, a named local its slot

Family: locals

**Symptom:** the game builds an object, then passes its stack slot by reference (`lea edx, [esp + 4]`, `push edx`) and
destroys it right after the call, while cl pushes `eax`, what the constructor returned. Seen in `CHandObject::ProcessControl`
(`0059ec40`) for Android's `GetMatrix() = CMatrix(pMatrix, false);`.

**Try:** cl uses the constructor's return value for a temporary and the slot's address for a named local. A named local at
function scope gives the `lea` but is destroyed at the end of the function. In a block of its own,
`{ CMatrix matrix(pMatrix, false); *m_pMat = matrix; }`, both match (#205, FAKEMATCH #551).
