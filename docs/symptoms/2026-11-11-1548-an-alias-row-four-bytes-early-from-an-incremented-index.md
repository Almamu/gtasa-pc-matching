# An alias row four bytes before an array, from an index the original increments first

Family: tools

**Symptom:** `--accept` says `REFUSED`: the file's row has an array at one label, and the function's reference goes to
the label 4 bytes after it. Seen in `CEntity::ModifyMatrixForTreeInWind` (534e90, #4): Entity.csv had
`?WindTabel@@3PAMA,unk_8ccf2c`, and the function's `WindTabel[...]` went to `unk_8ccf30`.

**Seen:** the original reads `WindTabel[i]` and `WindTabel[(i + 1) & 15]` as `inc ecx; fmul [ecx*4 + 8ccf2c]; and ecx,
0Fh; fmul [ecx*4 + 8ccf30]`: cl adds the 1 first and takes 4 off the displacement. The row came from the draft, whose
first reference was the `- 4` one. `8ccf2c` is the last four bytes of `CClock::daysInMonth`, and the 16 floats of the
table start at `8ccf30`, which PC_PlantsMgr.csv already had.

**Try:** when a row is refused for being 4 (or an element's size) bytes off, look at the data at both labels before
changing anything: the array starts where its values do. Fix the row by hand, as `REFUSED` says.
