# Brackets round a member read through two pointers load it first

Family: floats

**Symptom:** a commutative x87 op whose `fld` operand is a member reached through two pointers (`mov ecx, [esi +
384h]; fld [ecx + 4]; fmul [esp + 90h]`) against a stack local, a parameter or even a global. By the operand kinds of
docs/symptoms/2026-11-12-1732-cl13-what-orders-a-commutative-x87-ops-operands.md, a member read through a pointer always
comes last, so no operand order or statement order in the source gives this.

**Try:** parentheses round that member, `fStrikeDamage * (pHitCar->pHandling->fMass) * 0.01f`. In scratch units
(`/home/owner/.cache/gtasa-pc/helpers/x87a/a6.cpp`) `(p->q->a) * s` loads `p->q->a` first against a local `s`, a
parameter or a global, where `p->q->a * s` and `(p->q)->a * s` load `s` first. Round a member through ONE pointer,
`(p->a) * s` (`a5.cpp`), or round a local, the brackets change nothing. A named local copy (`float fMass =
pHitCar->pHandling->fMass;`) or an inline getter returning the member also puts the member first, but cl then hoists
its load above the call's pushes. It matched CTaskSimpleFight::FightHitCar (61d0b0) as a FAKEMATCH (#2055): the
original's own form isn't known.
