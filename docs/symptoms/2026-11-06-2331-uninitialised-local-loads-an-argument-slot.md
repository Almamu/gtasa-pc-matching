# An uninitialised local loads an argument's slot

Family: locals

**Symptom:** a load from an argument's stack slot that nothing goes on to use as that argument, just before a loop, with the
value only returned afterwards. `CTimeInfo::FindOtherTimeModel` has `mov eax, [esp + 0x2c]` at `4c4852`. With `pTimeInfo = NULL`,
as Android has it, the frame is 4 bytes bigger and the registers all move.

**Try:** declare the local with no initial value. `CTimeInfo *pTimeInfo;` matched at once: nothing can reach the `return` without
it being set by the loop, as `i == 20000` returns NULL first, so the original had no need of one.
