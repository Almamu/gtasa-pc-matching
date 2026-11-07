# A __real constant first used in a file sits with that file's data

Family: data

**Symptom:** a run of float constants just before a file's vtable or strings looks like the file's own read-only data, and
you can't tell which of them are named constants.

**Try:** `__real@` constants are COMDATs, so one that no earlier file used lands in the first file that does: watercannon.cpp's
`1.5999999f` at `872a64` is `__real@3fcccccc`, `1.8f - 0.2f` folded from `CGeneral::GetRandomNumberInRange(0.2f, 1.8f)`
(`CWaterCannon::Render`, #313), and it aliases like any other literal. A value that appears there although its `__real` is
elsewhere can't be a literal: `0.5f` at `872a58`, with `__real@3f000000` at `858b8c`, and the two `0.1f`s at `872a28` and
`872a2c`. Those are named constants with no Android name, declared `extern "C" const float unk_872a58;` as in Transmission.cpp.
