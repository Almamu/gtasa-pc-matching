# Overloaded virtuals go in the vtable in reverse

Family: classes

**Symptom:** a vtable in `asm/rdata` doesn't follow Android's declaration order where a virtual is overloaded. Android's
`CEntity` declares `Add()` and then `Add(const CRect &)`, while `_ZTV7CEntity` (and `_ZTV6CDummy`, `_ZTV9CDummyPed`) has
`_ZN7CEntity3AddERK5CRect` in slot 1 and `_ZN7CEntity3AddEv` in slot 2.

**Try:** nothing: declare them in Android's order. `cl` puts the two in the reverse of their declared order, so `CDummyPed`'s vtable compared clean entry by entry with `Add()` declared first
(`src/Game/Core/Entity.h`).
