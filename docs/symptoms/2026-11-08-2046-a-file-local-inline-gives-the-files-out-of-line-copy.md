# A file-local inline gives the file's out-of-line copy

Family: calls

**Symptom:** a placeholder of a few bytes in a file's range is a header inline's body (`sub_50e420`, CPlaceable's
`m_pMat ? m_pMat->GetUp() : CVector(0, 0, 1)` among Camera.cpp's functions), and other units' aliases already call it
by that name (`?GetUp@CPlaceable@@QBE?AVCVector@@XZ,sub_50e420` in clouds.csv), while Placeable.h declares the
function out of line.

**Try:** define it `inline` in the file, as #1078 does for GetRight: Camera.cpp then inlines it where the original does
(`CCam::GetCoreDataForDWCineyCamMode`, 517130) and emits the out-of-line copy, which `try-func.py` accepts at the
placeholder's address under the decorated name. The other units' rows keep pointing at it.
