# Disjoint block scopes share a slot

Family: locals

**Symptom:** the frame is smaller than the locals add up to, or two locals in separate blocks use the same `[esp + n]`.

**Try:** Give each its own `{ }`: a later local shares the slot if it's at most twice the slot's current size. Measured on
13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `{ char b; ... } { short s; ... } { int i; ... }` is one 4-byte slot (a
`push ecx` frame), `{ char b; ... } { int i; ... }` is two. `{ int i; ... } { int v[2]; ... }` shares an 8-byte slot, and `{
int i; ... } { int v[3]; ... }` takes 16 bytes.
