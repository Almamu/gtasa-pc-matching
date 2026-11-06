# cl folds a test that stores NULL when the value is NULL

Family: flow

**Symptom:** the original loads a pointer, compares it with a register zeroed at the top (`cmp eax, esi`, `je`), and
stores either the pointer or that zero (`mov [...], eax` / `mov [...], esi`), and cl 13 makes it one plain copy.
`RwIm3DSetRenderPipeline` (#360) does this for each case of going back to the platform's pipeline, and the SDK's own
`baim3d.obj` has the same bytes. `if (p != NULL) x = p; else x = NULL;`, the same with `pipeline` (NULL on that path) in
place of NULL, and `x = (p != NULL) ? p : NULL;` all give cl's copy.

**Try:** nothing found yet: it stays a draft.
