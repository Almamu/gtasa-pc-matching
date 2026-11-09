# The condition around a call decides whether it inlines

Family: calls

**Symptom:** an inline member the original expands is called out of line at the end of a big function.
`CCam::Process_FollowPedWithMouse` (`50f970`) ends with `if (fading in && CDraw::FadeValue > 128) { ...;
TheCamera.pTargetEntity->UpdateRwMatrix(); }`; with the test written as `TheCamera.m_bFading &&
TheCamera.m_iFadingDirection == CCamera::FADE_IN && CDraw::FadeValue > 128`, the logging compiler gave
`CEntity::UpdateRwMatrix` `early=35 weighted=110` against `inlT=74`, so it stayed a call.

**Try:** Android's `TheCamera.GetFadingDirection() == FADING_IN && CDraw::FadeValue > 128`, the same tests after
inlining: `UpdateRwMatrix` then inlined as in the original. The `weighted` score depends on the call site, and the
same code written as three source conditions weighed more. With Android's `?:` in `GetFadingDirection`, the inlined
copy left a `sete` and a compare with `FADING_IN`; two `if`s with returns (the out-of-line `50adf0` matches either way)
compare the direction directly, as the original does.
