# fabs of a double constant, compared with a float

Family: floats

**Symptom:** the original loads a double constant 0.0 (`fld qword ptr [unk_859ef8]`), takes `fabs`, and compares it
with a float static (`fcomp dword ptr [...]`), as a test before a line-of-sight call. `fabs(0.0) < f` gives `fld
dword ptr [f]; fcompp`: the comparison is done in double, with the float loaded as an operand. Seen in
CCam::Process_DW_CamManCam (51b120), whose static is Android's unused heightToleranceToAcceptLampPosts.

**Try:** `(float)fabs(0.0) < heightToleranceToAcceptLampPosts` gives the original's instructions. cl doesn't fold
`fabs` of a constant. `fabs(0.0f)`, `CMaths::Abs(0.0f)` and `ABS(0.0f)` came out further off. The function is a draft
for another reason.
