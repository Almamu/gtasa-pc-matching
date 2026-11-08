# PC's steering clamps are two ifs, and its MINs take the constant first

Family: floats

**Symptom:** in carctrl.cpp's car steering (#27), Android's `AngleDiff = MAX(AngleDiff, -MaxSteerAngle); AngleDiff =
MIN(AngleDiff, MaxSteerAngle);` gives `test ah, 41h; je` where the original has `fld st(0); fchs; fld AngleDiff; fcomp
st(1); test ah, 5; jp` and then `test ah, 41h; jne`; and `*pGasPedal = MIN(SpeedDiff / 10.0f, 1.0f)` loads the quotient
before the 1.0 where the original loads the constant first (`fld [1.0]; fcomp st(1); test ah, 5; jp`).

**Try:** `if (AngleDiff < -MaxSteerAngle) AngleDiff = -MaxSteerAngle; if (AngleDiff > MaxSteerAngle) AngleDiff =
MaxSteerAngle;` and `MIN(1.0f, SpeedDiff / 10.0f)` (the same for the brake's `MIN(0.5f, ...)`). That matched
`SteerAICarWithPhysicsHeadingForTarget` (433280) and `SteerAICarWithPhysicsFollowPreRecordedPath` (432dd0) and fixed the
same spots in the escort and mission steering.
