# Accepting a call to an accepted C function writes an offset alias

Family: tools

**Symptom:** after a successful `--accept`, `build.py --link-only` fails with `undefined reference to 'loc_80868a + 406'`,
or `config/aliases/<unit>.csv` gets a row like `_RwMatrixMultiply,_RwMatrixUpdate + 16`. The listing showed the call going
to the right address under a neighbour's name (`_RwErrorSet -> 808820 loc_80868a + 406`). It happens when the callee is an
accepted RenderWare function whose asm label is an Itanium name (`_Z10RwErrorSetP7RwError`, now only in
`config/labels/`): `try-func.py` names the address after the nearest asm label left before it. Seen accepting `balist.c`
and `basync.c`'s functions (#377), whose callees `RwErrorSet`, `_rwerror` (#472) and `RwMatrixMultiply` (#461) were
accepted, and it also overwrote `basync.csv`'s good row.

**Try:** after accepting, read the unit's alias file and put the label back: `_RwErrorSet,_Z10RwErrorSetP7RwError`,
`__rwerror,_Z8_rwerroriz`, `_RwMatrixMultiply,_Z16RwMatrixMultiplyP11RwMatrixTagPKS_S2_` (other units' files have the
same rows). The link then matches.
