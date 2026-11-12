# Under VC6, an inlined helper's locals want their initialisers at the declaration

Family: locals

**Symptom:** RenderWare (VC6) caller with a small static helper inlined into it: one load sits one instruction late
(`_TraceClusterScopes`, 80f970: `stheadref` loaded after `q` where the original loads it before), and writing the
helper as Android does, with `RwScopeTrace *proot, *qroot;` and then `proot = p;`/`qroot = q;`, puts it 217 bytes off.

**Try:** the same code with the initialisers on the declarations (`RwScopeTrace *proot = p; RwScopeTrace *qroot = q;`,
`RwScopeTrace *prootfinalpage = proot;`) matched `_TraceClusterScopes` with Android's `_ScopeTraceMerge` otherwise
unchanged. Walking `q` itself (no local) was the 1-instruction draft; a `qroot` declared and then assigned was 217 off
again. So try both placements of each initialiser, not only the one Android writes.
