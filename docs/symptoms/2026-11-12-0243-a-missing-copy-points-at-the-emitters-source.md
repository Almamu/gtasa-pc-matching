# A copy no compiled file emits points at a difference in the source of the file whose run it's in

Family: calls

**Symptom:** an unreferenced (or alias-called) small function in a file's run of inline copies, whose name is clear from its
body and Android's headers, but no object in the build emits a symbol with its bytes, so the byte sweeps
(2026-11-11-0641, 2026-11-11-2121) pass it by.

**Try:** compare the body with Android's form of the inline and with how the file of that run uses it, and write that file
or header as Android does. Eight matched this way (2026-11-12, `untried-quiet-chunks-zsrv`):

- `54f070`, `CMatrix::SetTranslate(const CVector &)`: Placeable.cpp's `CSimpleTransform::UpdateMatrix` passed the three
  components; Android's `pMatrix->SetTranslate(m_translate);` emits the copy and UpdateMatrix still matches.
- `4d83a0`, `CAEAudioHardware::~CAEAudioHardware()` (`add ecx, 0E14h; jmp ~CAEStreamThread`): the header declared a
  destructor nobody defined; Android has none, and the implicit one is the copy, with the global's atexit thunk still
  matching.
- `40fc80`, `CColPoint::operator=`: called through alias rows from three files; Android defines it in a `ColPoint.cpp` of
  its own, and that file, between ColModel.cpp and ColSphere.cpp, matches as written.
- `6a0540`, `CDoor::Init`: its copy ends `add edx, [esp+14h]`, so `m_nDirn = nDirn + nExtraFlags;` where Android ors them
  (the callers' constant arguments fold the same either way).
- `5b9e40`/`5b9eb0`, `CVehicleAnimGroup::From` and `Set`: the copies interleave the door start and stop times, so both
  arrays go in one loop (Android's `From` has it; its `Set` still has two loops).
- `4c63b0`/`4c4c20`, `CModelInfo::ReInit2dEffects` and `CBaseModelInfo::Init2dEffects`: real functions Android has, which
  sat among copies.

A try that only matched with an invented loop shape (`CMatrix::Scale(float, float, float)` at `5a2e60`, ProcObjects.cpp's
copy: a nested loop over the parameters as an array, or a dummy inner loop) was left in asm.
