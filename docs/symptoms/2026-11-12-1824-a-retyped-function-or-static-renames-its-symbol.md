# A retyped function or static renames its symbol

Family: tools

**Symptom:** after changing a header's return type (`Bool8` to `bool`) or a static member's type (`int32` to `UInt32`),
the build stops with `undefined reference to '?m_CurrentStoredValue@CTimeCycle@@2IA'`, or `try-func.py` says the
function isn't in its file. cl puts both in the decorated name: `?NoPolice@CCullZones@@SAEXZ` returns `unsigned char`
(`E`) and `SA_NXZ` returns `bool` (`_N`); `@@2HA` is an `int` static and `@@2IA` an `unsigned int` one.

**Try:** rename the symbol everywhere the config names it: the function's row in `config/matched/` and every
`config/aliases/` row that maps it to its label (the labels themselves are Android's names and don't change). hd1's
header audit did this for the twelve `CCullZones` getters, `CStreaming::IsVeryBusy`, `CPed::CanBeDeleted`,
`CTimeCycle::m_CurrentStoredValue` and others, after which the build matched again. A type that only changes the
symbol is neutral in the bytes: `CCullZones::NoPolice` matches returning `bool` or `Bool8`, as `return true;` and
`return false;` are `mov al, 1` and `xor al, al` either way.
