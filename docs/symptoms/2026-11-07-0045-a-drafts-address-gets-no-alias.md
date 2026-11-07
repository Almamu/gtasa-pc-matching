# A function that's only a draft elsewhere gets no alias

Family: tools

**Symptom:** after accepting `SkinGetBonePositions`, the link stops with `undefined reference to RwMatrixInvert`.
`RwMatrixInvert` is a draft in `bamatrix.c`, and `--accept` skips the alias of anything in `config/matched/`, as if it were
compiled, without looking at its status.

**Try:** add it to the source's file in `config/aliases/` by hand, here `_RwMatrixInvert,_Z14RwMatrixInvertP11RwMatrixTagPKS_`.
