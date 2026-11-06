# RenderWare's compiler hoists a load both arms start with

Family: floats

**Symptom:** the original loads a float before the branch (`fld [eax + 0x84]`), and one arm goes on with
`fdivr [1.0f]` while the other uses it as it is; the reciprocal of a member that isn't hoisted is `fld [member]` /
`fdivr [1.0f]` too. cl 13 writes `1.0f / camera->farPlane` as `fld [1.0f]` / `fdiv [farPlane]` and never hoists the load.
Seen in `CameraUpdateZShiftScale` (`7ee200`, #359), whose SDK object (48 build 9044) has the game's bytes.

**Try:** assign the member to the local before the branch (`zInSup = camera->farPlane;`) and divide the local
(`zInSup = 1.0f / zInSup;`); for one not hoisted, assign it and divide it in two statements in the arm. That matched, and
is a FAKEMATCH (#459).
