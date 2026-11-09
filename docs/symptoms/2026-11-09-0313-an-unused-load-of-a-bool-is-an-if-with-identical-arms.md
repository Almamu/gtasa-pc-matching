# An unused load of a bool is an if whose arms are the same

Family: flow

**Symptom:** the original loads a global bool into `al` (`mov al, byte ptr [unk_ba6793]`) and never tests it, in the
middle of a float expression. unk_ba6793 is `FrontEndMenuManager.m_PrefsUseWideScreen` (FrontEndMenuManager + 0x4b).
Seen in CCamera::AvoidTheGeometry (514030), next to `CDraw::GetAspectRatio()`; CDraw::CalculateAspectRatio reads the
same flag with identical arms (#391).

**Try:** an if on the bool whose arms are the same, each with the whole expression: `if (FrontEndMenuManager.
m_PrefsUseWideScreen) fTanFOV = fTanFOV * CDraw::GetAspectRatio() * fAvoidTweakFOV; else fTanFOV = fTanFOV *
CDraw::GetAspectRatio() * fAvoidTweakFOV;`. cl merges the arms and drops the test but keeps the load, at the original's
place. With only the aspect ratio in the arms and `*= fAvoidTweakFOV` after, the last multiply moved past the next load.
