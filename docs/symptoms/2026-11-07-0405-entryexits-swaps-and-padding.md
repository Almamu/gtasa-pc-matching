# entryexits.cpp has the rewritten encodings in eight functions

Family: tools

**Symptom:** more of what [some-of-the-original-isnt-what-cl-emits](2026-11-06-2358-some-of-the-original-isnt-what-cl-emits.md)
describes, all in one file. `SetEntryExitFlag`, `SetEntryExitFlagWithIndex`, `EnableBurglaryHouses`, `DeleteOne`, `Shutdown`,
`ShutdownForRestart`, `PostEntryExitsCreation`, `CPool<CEntryExit>::New`, its constructor and `EntryExitPool__atIndex` differ from
`cl` only in the base and index of one flag read, and the last two loop functions also pad with three `nop`s (`jmp short` over
them) where `cl` has `lea ecx, [ecx]`. `ResetAreaCodeForVisibleObjects` has a 3-byte `lea esp, [esp]` for `cl`'s 7 bytes, and four
bytes of junk after its `ret`. Its neighbours `GetSlot`, `GetIsFree` and `SetEnabled` in the same file match.

**Try:** nothing changes them. `GetEntryExit` in place of `GetSlot` keeps the swap in `SetEntryExitFlagWithIndex`. A draft that
other matching code needs (an inline it emits, or one that inlines into a matching function) can stay out of the `#ifdef`: it's
compiled, not linked, and `--draft` records it just the same.
