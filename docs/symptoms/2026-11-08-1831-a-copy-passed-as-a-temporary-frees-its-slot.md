# A copy passed as a temporary frees its slot for later temporaries

Family: locals

**Symptom:** a function that copies a vector to pass it beside the vector it changes, as Android's
`CVector SourceBeforeChange = Source; TheCamera.AvoidTheGeometry(SourceBeforeChange, ..., Source, FOV);`, has a frame one
vector bigger than the original's (0x24 against 0x18 in `CCam::Process_SpecialFixedForSyphon`, 517500, #26), and the
original's later cross product and target delta reuse the copy's slot.

**Try:** pass the copy as a temporary, `AvoidTheGeometry(CVector(Source), ...)`: it ends with the statement, and the
function matched.
