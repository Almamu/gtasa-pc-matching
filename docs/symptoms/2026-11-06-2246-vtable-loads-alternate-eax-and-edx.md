# Vtable loads alternate eax and edx

Family: calls

**Symptom:** virtual calls in a row load their vtables in `eax` and `edx`, and yours has them the other way round.

**Try:** Count what comes before them: it's the same rotation of eax, ecx, edx, with `ecx` held by `this`. Measured on
13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `a->go(); b->go(); c->go(); d->go();` gives eax, edx, eax, edx. An
argument moves the phase: `a->arg(r->w); b->go(); c->go();` loads `r->w`'s pointer and value in edx, and the vtables in eax,
eax, edx. Putting that argument in a local of its own makes no difference.
