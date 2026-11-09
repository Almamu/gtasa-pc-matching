# An fdiv by a pooled constant is a static const divisor

Family: floats

**Symptom:** the original divides by a shared `__real` constant (`fdiv dword ptr [unk_859e80]`, 1000.0f, then `fmul`
by 0.5f), where `x / 1000.0f * 0.5f` or `0.5f * (x / 1000.0f)` comes out as one or two `fmul`s: cl 13 turns a
division by a float literal into a product by its reciprocal and folds it with the next factor.

**Try:** divide by a `static const float` holding the literal (Android's `GAME_AIR_RESISTANCE_MASS`, from
handlingMgr.h): the division is kept, and the operand still goes to the pooled constant. Seen in
`CRunningScript::ProcessCommands2100To2199`'s SET_VEHICLE_AIR_RESISTANCE_MULTIPLIER (470a90, #60).
