# A loop counter zeroed ahead of the other initialisers, or of a call, is a while loop

Family: loops

**Symptom:** the original zeroes a loop's counter before something that comes ahead of the loop in the source: before
another local's `or esi, -1`, or before a call (`xor esi, esi; call ResetSettingOrder`). A `for (i = 0; ...)` sets the
counter after them, with other registers. Matches had a counter set where it's declared and a `for (; ...)` with no
initialiser. Seen in `CScriptResourceManager::AddToResourceManager` (`4704b0`, #901) and
`CControllerConfigManager::GetFirstKeyboardControllerText` (`531e90`, #842).

**Try:** a `while` loop, with the counter set where it's declared and incremented at the end of the body:
`int32 loop = 0, free_index = -1; while (loop < 75) { ...; loop++; }`. Both matched. Android's `for (loop = 0; ...)`, with
`free_index = -1` set before it, and an `else if` for the second test were 5 bytes off. In
`COnscreenTimer::AddClock` (`44cd50`, #588) a `while (loop < 1)` stepping a counter and a pointer matched where only a
`do`/`while` had.
