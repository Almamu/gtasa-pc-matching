# A float max/min stored with fld/fstp in each arm is a named float local

Family: floats

**Symptom:** a `MAX`/`Min` that writes back into a member or global: the original selects the value on the x87 stack
and stores it with `fstp` (in each arm, or once at the join after a `fstp st(0); fld b`), where `m = MAX(m, k)`
drops the self-assignment and stores the constant with `mov [m], imm`, and `g = Min(Min(g, a), b)` copies `b` with
`mov eax, b; mov g, eax`. Seen in `CPopCycle::UpdatePercentages` (610770, about 430 bytes) and
`COccluder::ProcessLineSegment` (71e130, 404 bytes).

**Try:** the result in a named float local stored by a second statement (`float PercCops = CMaths::Max(m_fPercCops,
0.1f); m_fPercCops = PercCops;`). cl keeps a float local on the x87 stack and stores it with `fstp`; no form without
a local does. It's the same signature as docs/symptoms/2026-11-12-2235-a-value-left-deep-on-the-x87-stack-is-a-named-local.md,
so the local is the original's (#616, #695 closed). One local per value or one reused for all four gives the same bytes.
