# A char array initialised with one character, not a one-character string

Family: locals

**Symptom:** a local `char` array is set up with a byte store and a whole number of dwords of zeros (`mov byte ptr
[esp + 0ECh], dl` with `dl` 20h, then `mov ecx, 8; lea edi, [esp + 0EDh]; rep stosd` for a 33-byte array), where ours,
from Android's `char text1[33] = " ";`, stores the two-byte string as a word and zero-fills the rest with seven dwords, a
`stosw` and a `stosb`. Seen in `CFileLoader::Load2dEffect`'s road sign case (`5b7670`, #152), four arrays in a row.

**Try:** `char text1[33] = {' '};`: one byte copied, then 32 zeros, which is the original's `rep stosd` of 8. The whole
function matched with that change alone.
