# A pad inline tested after GetPad's call

Family: calls

**Symptom:** `CPad::GetPad(0)` is called, its result unused, and a static of `CPad` (`NewKeyState.kLEFT`) is compared after
the call (`call GetPad / cmp word ptr [kLEFT], 0 / jne`), where an inline `return NewKeyState.kLEFT != 0;` loads and
`setne`s before the call, and one returning the `int16` loads it into a register before the call.

**Try:** an inline that branches, `if (NewKeyState.kLEFT) return true; return false;`, gives the test after the call, as the
`&&` forms of the `JustDown` inlines do (`CMenuManager::UserInput`). With no name for the inline, reading the static
through the pad, `CPad::GetPad(0)->NewKeyState.kLEFT`, gives the same bytes; that one is a FAKEMATCH (#811).
