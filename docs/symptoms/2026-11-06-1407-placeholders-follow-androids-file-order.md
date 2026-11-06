# Placeholders follow Android's file order

Family: game

**Symptom:** a placeholder (`nullsub_94`, `sub_532270`) sits between named functions of a chunk, with a body too small to
tell it apart from any other stub, and no callers or only placeholder ones.

**Try:** read the Android source file top to bottom and line it up with the addresses. `Game/Core/Debug.cpp` here is
`DebugInitTextBuffer`, `nullsub_94`, `DebugDisplayTextBuffer`, `sub_532270` and `sub_532280`, and Android's `Debug.cpp`
has `DebugInitTextBuffer`, `DebugAddText`, `DebugDisplayTextBuffer`, `GetReturnAddress` and `GetStackPointer`, the last two
both `return NULL`, which is what the two placeholders do (`xor eax, eax`). `nullsub_94` was confirmed by its callers:
`sub_56D370` is Android's `ObrInt` (`IntToStr(Num, obrstr)` then `DebugAddText(obrstr)`). The two `NULL` stubs have no
callers, so for them the order is the only evidence. The function just before, `sub_532230` (a lone `ret`, filed under
`Crime.cpp`, #148), is in the place of Android's first one, the empty `SetupExceptionHandler`.
