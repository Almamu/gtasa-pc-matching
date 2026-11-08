# A float constant passed to CMaths::Pow loads as a double

Family: floats

**Symptom:** the original loads a float from `.rdata` and calls `__CIpow` (`fld dword ptr [unk_863b68]; fld dword ptr
[ms_fTimeStep]`), where ours, from `CMaths::Pow(0.98f, CTimer::GetTimeStep())`, loads `fld qword ptr` of a double: the
inlined `powf` converts its argument, and cl folds the conversion of a literal.

**Try:** a `static const float` at file scope, as Android's `TweakFloat` globals are: `static const float
POOL_BALL_VERTICAL_SPIN_RES = 0.98f;` gave the float load, and the whole of `CPhysical::ApplyFriction()` (5483d0) matched.
The other constant, `CTimer::GetTimeStep() * 0.001f`, matched either way.
