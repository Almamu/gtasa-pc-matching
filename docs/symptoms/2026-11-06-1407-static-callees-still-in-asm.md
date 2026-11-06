# A static callee that's still in asm has to be declared extern

Family: calls

**Symptom:** Android has a callee as `static` in the same file, like `PadHandler` in `Code/win/event.cpp`, but here it's
still in asm, often under another unit: the handlers and `HandleKeyDown`/`HandleKeyUp`/`HandlePadButton*` at
`743df0`-`744a1f` are listed under `Game/Weapons/WeaponInfo.cpp`, right before `AttachInputDevices` (`744a20`). A
`static` declaration with no body won't compile once it's used, as `cl` wants a static function defined.

**Try:** declare it without `static` until it's decompiled into the file. Only taking its address or calling it compiles
the same either way: `AttachInputDevices` matched with `RsEventStatus KeyboardHandler(RsEvent, void *);`, and `try-func.py`
put `?KeyboardHandler@@YA?AW4RsEventStatus@@W4RsEvent@@PAX@Z,_Z15KeyboardHandler7RsEventPv` in `config/aliases/`. Make it
`static` again when its body comes in, and move those functions to `Game/win/event.cpp` then.
