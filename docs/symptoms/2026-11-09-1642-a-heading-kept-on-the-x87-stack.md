# Two members and an inline setter from one converted float

Family: floats

**Symptom:** the original converts a heading once, then `fld st(0); fst [esi + 558h]; fstp [esi + 55ch]; fstp [esp + N]`
and passes the local to an inlined `SetHeading`, where converting the parameter in place (`NewHeading = NewHeading *
k;`) stores it to the parameter's slot and copies it with integer moves. Seen in
`CGameLogic::RestorePlayerStuffDuringResurrection` (`442060`, #41).

**Try:** a local for the two members and the conversion written again for the setter:
`float Heading = NewHeading * (PI / 180.0f); m_fCurrentHeading = Heading; m_fDesiredHeading = Heading;
SetHeading(NewHeading * (PI / 180.0f));` matched. `SetCurrentHeading`/`SetDesiredHeading` calls, a chained assignment,
and the expression written three times did not.
