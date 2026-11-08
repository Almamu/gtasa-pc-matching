# A float && returned as a bool

Family: floats

**Symptom:** a function returning two float comparisons has `mov eax, 1` and `xor eax, eax` returns (a comparison's value,
not `mov al, 1` / `xor al, al`), and the first test's failure has its own block of `fstp st(0)` before a shared `xor eax,
eax`, laid out after the second test's `ret`. Android's `if (vDiff.MagnitudeSqr() < r * r) return DotProduct(...) > 0.0f;
return false;` gave `xor al, al` for the first failure, with its pops after the `xor`. Seen in
`CPedIntelligence::IsInSeeingRange(const CVector &)` (`600c60`, #55).

**Try:** one `return` with `&&`: `return vDiff.MagnitudeSqr() < m_fSeeingRange * m_fSeeingRange &&
DotProduct(vDiff, m_pPed->GetMatrix().GetForward()) > 0.0f;` matched.
