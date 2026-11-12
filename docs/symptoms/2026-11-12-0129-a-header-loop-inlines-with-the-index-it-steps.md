# A header inline's loop keeps the index it steps

Family: loops

**Symptom:** a function inlines a shared header loop (`CMatrix::Scale`) and the original addresses the data from the
frame with a scaled index (`fld st(0); add eax, 4; cmp eax, 0Ch; fmul [esp + eax*4 + 40h]`), where ours walks a pointer
with a down-counter; the frame slots of the objects around it can come out swapped as well.

**Try:** the inline's own loop form, in the header. `C3dMarkers::DirectionArrowsDraw` (7211f0) matched, frame included,
once `Scale` stepped its row index by 4 up to 12 with the three columns written out (`for (i = 0; i < 12; i += 4) {
(&xx)[i] *= s; (&xx)[i + 1] *= s; (&xx)[i + 2] *= s; }`). Android's `i < 3` with `i * 4` unrolls the loop there, and a
nested loop over the columns gives the pointer walk. The out-of-line copy (459350) and the other users were unchanged;
only PedGroup.cpp's pad (FAKEMATCH #1602) had to be re-tuned (63 to 3). Run the full build after such a change.
