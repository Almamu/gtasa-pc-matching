# Accepting a call to another file's draft writes no alias

Family: tools

**Symptom:** after `--accept`, `build.py --link-only` fails with `undefined reference to 'RwMatrixInvert'` (accepting
`RtSlerpInitialize` in `rtslerp.c`) or `'RwStreamOpen'` (`RtPNGImageRead` in `rtpng.c`), and the unit's
`config/aliases/` file has no row for it. The callee is a draft in another file (`bamatrix.c`'s and `bastream.c`'s rows
in `config/matched/` say `nonmatching`), so the matching build doesn't compile it, but `try-func.py` takes any row of
`config/matched/` covering the address for a compiled function and leaves the name alone.

**Try:** add the row by hand, with the asm's label: `_RwMatrixInvert,_Z14RwMatrixInvertP11RwMatrixTagPKS_`,
`_RwStreamOpen,_Z12RwStreamOpen12RwStreamType18RwStreamAccessTypePKv`. The link then matches (#355).
