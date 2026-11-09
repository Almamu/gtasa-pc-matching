# Copies that pairing by c++filt misses

Family: tools

**Symptom:** pairing unrecorded functions with unrecorded symbols a compiled file emits, by the qualified name `c++filt`
gives the function's label, skips labels it can't read: placeholders written `Class__Method` (`CPhysical__GetMoveSpeed`,
`CEventHealthLow__ctor`) and Android names cut short (`_ZN12CEventDamage4FromERKS`, missing its last `_`). 28 such
functions compared byte for byte with a copy some compiled file already emits (`CEventDamage::From` among them, whose
source was already in `Events.cpp`).

**Try:** read the nested name by hand (the length-prefixed parts after `ZN`/`ZNK`, `C1`/`C2` for a constructor and
`D0`/`D1`/`D2` for a destructor), and take `Class__Method` as `Class::Method`, with `ctor`/`dtor` for the constructor
and destructor. Each pair still has to compare with `try-func.py`: most of a class's overloads share one label.
