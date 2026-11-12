# Two copies with the same bytes told apart by what their references' alias rows say

Family: tools

**Symptom:** two names with the same masked bytes fit two still-asm slots (`CPopulation::SetNumPedsInGroup` and
`SetNumCarsInGroup` at `5b9fb0`/`5b9fd0`, the bank and track loaders' `??_G` at `4d8670`/`4d8690`), and `try-func.py` says
`matches` for each name at both addresses: a reference to a placeholder label (`unk_c0ecc0`, `sub_4dfb20`) passes the name
check whatever the source names.

**Try:** read the reference lines of the listing (`?m_nNumPedsInGroup@CPopulation@@2PAFA -> c0ecc0 unk_c0ecc0`) and check
them against the alias rows other files already have for those names (`grep -rh m_nNumPedsInGroup config/aliases`): the
slot whose placeholder the existing rows give that global, or whose callee is already matched under the name the copy
calls (`4e0940` is `??1CAETrackLoader`), is the name's. A reference to a named label (`_ZN5CDraw13ms_fNearClipZE`) settles it
by itself: `CDraw::GetNearClipZ`/`GetFarClipZ` passed only at `420bc0`/`420bd0` of the 19 slots with their masked bytes.
