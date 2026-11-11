# A half angle in radians is Android's DEGTORAD macro

Family: floats

**Symptom:** `x * 0.5f * PI / 180.0f` comes out as one `fmul` by a folded constant, where the original multiplies by 0.5
and then by PI / 180 (two `fmul`s). Seen in `CCamera::Find3rdPersonQuickAimPitch` (50ad40) and
`Find3rdPersonCamTargetVector` (514970), where Android writes the expression out.

**Try:** Android's Camera.cpp has `#define DEGTORAD(x) ((x) * PI / 180.0f)`. `DEGTORAD(Cams[ActiveCam].FOV * 0.5f)`
matched, as the macro's parentheses keep the argument's product apart (as in
docs/symptoms/2026-11-08-1445-parentheses-keep-a-float-constant-chain-apart.md). Where a file's text multiplies by
`PI / 180.0f` and the constants come out unfolded, look for Android's macro in that file first (#1022).
