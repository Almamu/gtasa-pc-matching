# A key behind a first include that pulls in every header moves only when another header leaves the stretch ahead of it

Family: tools

**Symptom:** a set of header moves puts PedGroup 5f8180 out of its window, so the moves need paying in PedGroup.cpp.
The function keeps only while CTaskComplexSequence's constructor, from TaskBasic.h, is in buckets 0..5 of C2's
constant table. Moving TaskBasic.h's own include doesn't pay it.

**Try:** look at what the unit's first include pulls in. PedGroup.cpp starts with Events.h, which includes Ped.h,
PedIntelligence.h, Vehicle.h, TaskAttack.h and more (Events.h:4-26). So most of the headers PedGroup.cpp names
between Events.h and TaskBasic.h are numbered already, and moving TaskBasic.h past them changes little (cmk, #4095).
What moves the key is a header Events.h doesn't reach, taken out of the stretch ahead of the key: placed after the
key, its symbols no longer come first. #4095's set was +30 on 5f8180's key. cmk swept 18 include moves, and the only
one that kept 5f8180 was World.h moved from after Camera.h (Android's place) to right after TaskBasic.h
(PedGroup.cpp:30-34). Stats 55a780 (+34 on its literals, +12 on its lists) was paid the same way: StatsDisplayList.h
moved from after PlayerPed.h to after Game.h (Stats.cpp:24-26), and only 3 of the 34 positions tried keep it.

This builds on inl's include-move rule
([11-24-0731](2026-11-24-0731-an-inline-defined-after-its-class-costs-3-where-an-in-class-body-costs-2-and-an-include-move-pays-a-header-change-only-where-the-fragile-units-key-is-a-header-symbol.md)).
When the key is a header symbol behind an include that pulls in everything, the payment is a different header leaving
the stretch ahead of it. aud50 checked both moves against the readable rule. An include order is a declaration order,
so it's a plain form, and the comment says why it's there and names Android's place. So neither needs a tag, like
#4054's text.h and #4063's VisibilityPlugins.h.
