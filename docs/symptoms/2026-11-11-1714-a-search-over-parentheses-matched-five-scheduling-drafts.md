# A search over parentheses matched five scheduling drafts

Family: floats

**Symptom:** a draft whose only difference is one or two instructions scheduled on the other side of an x87 one (an
integer load, a `mov` of a local, a register choice among the pushes), where operand orders, casts and locals didn't
move it.

**Seen:** a script that put, one at a time, parentheses round each assignment's or initialiser's right-hand side, round
each simple product or quotient, and round each member operand of one, then compiled the function, matched five of 22
such drafts in the gc3 area (the others were 4 to 43 bytes off and stayed there):

- `FxInfoNoise_c::GetValue` (4a5300) and `FxInfoJitter_c::GetValue` (4a5bb0): `randomVec.z = ((rand() % 10000) *
  0.0002f - 1.0f);`. Either matches with z's alone, and with all three components so, which is what's in the source.
- `Fx_c::AddSparks` (49f040): `float d = (1.0f - (float)j / (float)num);`, which fixed the registers of the calls in the
  loop, 34 bytes off before. The three `sparkDir += (GetRandomNumberInRange(...))` each matched as well (parentheses
  round a call, a FAKEMATCH by docs/symptoms 1525).
- `CFont::RenderFontBuffer` (719840): `x += RenderState.EdgeAmount + (RenderState.ScaleY * 17.0f);`. The draft's local
  for EdgeAmount wasn't needed.
- `CRenderer::ScanBigBuildingList` (554b10), by hand: `((BlockX - 15) * 200.0f) + 100.0f`, for both centres.

All are parentheses round a sum, a difference or a product, so they read as ordinary style and aren't tagged.

**Try:** the same search on any draft that's down to scheduling. It's about 3 s a try, 6 to 80 tries a function.
Parentheses round a whole call or a single member also move code, but those are FAKEMATCHes.
