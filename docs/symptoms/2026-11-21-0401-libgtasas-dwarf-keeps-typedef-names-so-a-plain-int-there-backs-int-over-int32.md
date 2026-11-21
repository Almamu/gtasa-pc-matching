# libGTASA's DWARF keeps typedef names, so a plain `int` there backs `int` over `int32`

Family: data

**Symptom:** a declaration's type spelling that no byte can see: `int32` and `int` are the same type here (`typedef int
int32`), with the same mangled name, so a build matches either way. `CCheat::m_nLastScriptBypasstime` was `int32`
(#3646).

**Try:** read the member's or global's type in libGTASA's DWARF. It names typedefs where the source used them
(`bool8`, `UInt8`, `Bool8`): in the same class `m_bHasPlayerCheated` is `bool8` and `m_aCheatsActive` `bool8[111]`.
So a bare `int` there is the source's `int`, not a typedef of it. aud11 (#3655) changed the member to `int`, which is
Android's text too (cheat.h:13, cheat.cpp:54), same bytes:

```cpp
    // Android's (libGTASA's cheat.h:197, DWARF type `int`, as Android's text spells it); nothing on PC reads it, ...
    static int m_nLastScriptBypasstime;
    static bool8 m_aCheatsActive[92];
```

The member's identity is a separate question: nothing on PC reads its 4 bytes (969190), and Android's `bool
m_bShowMappings` (libGTASA's cheat.h:199) would fit the same place, so the comment says it's undetermined.
