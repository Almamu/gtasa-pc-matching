# A run of inline copies belongs to the file whose code comes after it

Family: tools

**Seen:** `cl` writes the inline functions a file uses into its object ahead of the file's own functions (our
Collision.obj: `CMaths::Sqr`, the `CVector` operators and `DecompressTranslationVector` before `CCollision::Update`),
and the linker keeps the first object's copy of each name. So in `.text` a file's copies come in a run just before its
own code, and `functions.csv`'s unit for them is often the file before (Building.cpp, ColStore.cpp, Physical.cpp,
Gangs.cpp, PedIK.cpp):

- `404190`-`404590`, between `CBuilding`'s destructor and `CIplStore::AddIplsNeededAtPosn`: IplStore.cpp's.
- `411580`-`411e10`, after `CColStore`'s code, up to `CCollision::Update`: Collision.cpp's.
- `41bcc0`-`41bf50`, after bridge.cpp, up to `CCarAI::FindSwitchDistanceFar`: carai.cpp's.
- `5de710`-`5de890`, after `CGangs::Initialise`: Ped.cpp's, and `5fe8c0`, after `CPedIK::PitchForSlope`, is
  PedIntelligence.cpp's.

A few copies sit between a file's own functions (`441dd0`, `CAcquaintance::operator=`, among gamelogic.cpp's), so the
code after a copy, not only a run's end, says whose it is.

**Also:** `404350` (`mov eax, ecx; ret`) is `CVector::CVector()`: every caller passes it to `__vector_constructor` with
12-byte elements (`push 0Ch`), for `CVector` arrays, as `ComputeEntityDirs`'s in `657820`. lights.cpp had that name at
`735fc0`, which has the same bytes and no callers. Each name is in the original once, so `735fc0` is another
`mov eax, ecx; ret`, and nothing says which, so it's back in asm.

**Checked:** taking a file's real code to be its functions that are `NODUPLICATES` COMDATs in its object (inlines are
`ANY`), the file of the first real function after each copy already recorded as matching emits that copy for 3411 of
3553 copies whose next real function is recorded. Most of the 142 others are a file's own compiler-generated
destructors after its code (`??_GCBuilding` at `404130`), or copies our source doesn't use yet.

**Try:** for a copy with no emitter nearby, follow the copies after it to the first real function, and see whether that
function's file emits the copy, and that no file before it in `.text` emits it too.
