# 2026-11-12: Similarity sweep, dc4 part 1: CMatrix::Scale(float, float, float)

**Done:** 1 matches.

- `CMatrix::Scale(float, float, float)` (5a2e60, ahead of ProcObjects.cpp's code; ProcObjects.cpp's and specialfx.cpp's
  aliases both call it): matrix.h declared it without a body. `Scale(float)`'s loop with one factor per column matched.
  The body changes three functions elsewhere and nothing else, by a byte compare of the build against main's matching
  one: `CStats::ConstructStatLine` (#1259's pad, 3 bytes), `CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTask`
  (#1602's pad, 9 bytes) and `CCam::Process_DW_CamManCam` (51b120, 113 bytes, its stack slots; known to move with symbol
  numbers).

**Learned:** the sweep (each still-asm slot of 6 bytes and up outside Audio and dc2's units against every object function
of about its length, by `difflib` ratio from 0.75 to just under 1, and again from 0.6 against the symbols nothing has
matched) finds few near misses now: most hits are another getter of the same shape at another offset. The real ones were
`Scale`, `CDoor::Init` and `SinTabel`/`CosTabel`
([symptom](../symptoms/2026-11-12-0850-a-conversion-moved-into-an-inline-reorders-a-later-product.md)).

**Decided:** left
- `6a0540` `CDoor::Init`, Automobile.cpp's copy (between `CDoor`'s constructor and `RetAngleWhenClosed` in its run): the
  original adds the extra flags (`add edx, [esp + 14h]`, `m_nDirn = nDirn + nExtraFlags`) where Android's door.h and ours
  have `|`. #273 is zyqvolt's, so not touched.
- `4a1340`/`4a1360` (fxEmitter.cpp's `SinTabel`/`CosTabel`, taking radians): the body matches both, but
  `RotateVecAboutVec` moves (the symptom).
- `5df000` (Ped.cpp, a state test, `> 0x26` or one of six states): Ped.cpp's own function, not a copy; Android has
  nothing of that shape.
- `6e52d0` (#287's `CRenPar::InterpolateAll`), `5d8060`-`5d8090` (in zsrv's open #1910), `68b5f0`/`68b600`
  (TaskPlayer, claimed), PedAttractor's vector copies (std::), `479d10` (script13.cpp's run, dc2's).

**Next:** slots whose bytes match a copy the neighbouring object emits under a name already matched elsewhere, which the
earlier sweeps passed over by name (the next part).
