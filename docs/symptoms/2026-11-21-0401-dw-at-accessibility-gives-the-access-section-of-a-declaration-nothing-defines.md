# `DW_AT_accessibility` gives the access section of a declaration nothing defines

Family: classes

**Symptom:** a member function that's only declared (a payment for a count window, or a declaration Android's header
has and no unit defines) sits under `public:` or `protected:`, and nothing shows which: an undefined declaration emits
no symbol, so the mangled names' difference (`SAXXZ` public, `KAXXZ` protected) links nothing.
`CCheat::GenerateCheatHashKeys` was under `public:` (#3646, a payment, #3499, for Stats.cpp's window at 55a780).

**Try:** read the declaration's `DW_AT_accessibility` in libGTASA's DWARF: `DW_ACCESS_protected` at cheat.h:324 for
this one, and Android's header has it after `protected:` too (cheat.h:129-130, with `DoDebugCheats`, then `public:`).
aud11 (#3655) moved it there, same bytes:

```cpp
    // libGTASA's DWARF declares this (cheat.h:324, protected), as Android's header does (its cheat.h:129-130); no
    // libGTASA unit defines it, nor does PC: a payment (#3499) for Stats.cpp's count window (55a780), ...
    static void GenerateCheatHashKeys();

public:
```

An access specifier adds no symbol and no count, so moving a declaration between sections is free; the DWARF says
where it goes.
