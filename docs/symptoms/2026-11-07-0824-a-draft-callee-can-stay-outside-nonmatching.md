# A draft can stay outside `#ifdef NONMATCHING` for its callers

Family: calls

**Symptom:** a loop counter in `edx` across a call, which `docs/symptoms/*a-callee-earlier-in-the-file-changes-what-survives-a-call*`
explains, but the callee is a draft, so the matching build doesn't see its body.

**Try:** take the `#ifdef` off that draft, with a comment. A function that isn't accepted isn't linked, so its bytes don't
matter, and `cl` still learns which registers it uses. `CRadar::DrawRadarMask` matched as soon as
`TransformRadarPointToScreenSpace` was visible.
