# A zero added to one component turns that add's operands round

Family: floats

**Symptom:** after `v += dst;` the original adds x and y as `fld v.x; fadd dst.x` but z the other way round, `fld dst.z;
fadd v.z`, and a little later tests `fabs` of a double constant 0 against a static tolerance (`fld qword [0.0]; fabs;
fcomp [tolerance]`). Seen in `CCam::Process_DW_CamManCam` (`51b120`) and `CCam::Process_DW_BirdyCam` (`51b850`), both
right after Android's `vecTestLosTarget.Normalise(); vecTestLosTarget += dst;`.

**Try:** add a zero float to z after the `+=` and test the same zero: `float heightOffset = 0.0f; vecTestLosTarget += dst;
vecTestLosTarget.z += heightOffset;` ... `if (CMaths::Abs(heightOffset) < heightToleranceToAcceptLampPosts && ...)`. The
`+ 0` folds away but leaves z's add turned round, and `CMaths::Abs` of it gives the double 0. `vecTestLosTarget.z +=
0.0f;` alone turns the add round too. It matched `Process_DW_CamManCam`, as a FAKEMATCH (#1223): the local is a guess.
Writing the three adds out in either order, `operator+` either way round or an unused local didn't.
