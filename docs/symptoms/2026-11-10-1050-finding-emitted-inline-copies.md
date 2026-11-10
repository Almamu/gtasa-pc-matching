# Finding inline copies that only need accepting

Family: tools

**Symptom:** a function still in asm, often a destructor, `Clone`, `GetEventType` or a small `CVector`/`CMaths` helper,
whose symbol some compiled file's object already defines, because that file uses it and cl didn't inline it there.
About 150 such functions were waiting on 2026-11-10, 140 of them matching with no source change (#1429 to #1487).

**Try:** read every `config/aliases/` row whose label is a function still in asm, and check whether the decorated name is
defined (`T`/`t`) in the same file's object, `llvm-nm --defined-only build/src/<file>.obj`, swapping `??_E` for `??_G`.
Each hit goes through `try-func.py <file> <address> --symbol <name>`. Accepting adds alias rows, so run it again
afterwards: a second pass found 8 more. Three things stop it: a symbol another file's copy already matches at another
address can't be placed twice (`??0CVector@@QAE@XZ` at 404350, as lights.cpp's is at 735fc0: ld reports a multiple
definition); a constructor whose vtable entries are still placeholder labels in the last map fails the name check
(`?Clone@... went to CTaskSimpleHitFromBack__clone`), so accept the virtuals, run `build.py`, then the constructor; and a
copy only a draft calls isn't emitted by the matching build.
