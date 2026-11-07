# Code that went through the copy protection isn't cl's, and the other exe shows which

Family: tools

**Symptom:** a function right but for a swapped SIB byte, short or odd loop padding (`lea ecx, [ecx]` in 2 bytes, 3-byte
`lea esp, [esp]`, three nops, `shr ebp, 0`), junk after a `ret`, a 5-byte `push 10` or `66 83 F8` for `cmp ax, 1`. This confirms
[some-of-the-original-isnt-what-cl-emits](2026-11-06-2358-some-of-the-original-isnt-what-cl-emits.md), and explains its pool
notes. `deps/game/gta_sa.exe`, the cracked exe, has the same `.text` as our base but for 62 KB. There, 500 functions (62 KB of
4.5 MB) start with a `jmp` into its `.HOODLUM` section, where the code is, and 707 more have single instructions of 5 bytes or
more replaced by a `jmp` to a stub. The rest, 22322, are identical. Our base has all of it put back in place, and everything
below was already that way in the cracked exe (`CConversations::Clear`'s body at `156dff0`, the stolen
`movzx eax, [ecx + eax + 9]` of `CDamageManager::GetDoorStatus` at `401860`), so our base's maker didn't cause it. Whether the
protection or the crackers rewrote it can't be told from these files.

| Form | Moved functions | All others (1.27M instructions) |
|---|---|---|
| `8D 09`, `8D 1B`, `8D 24 24` padding | 69 | 0 |
| cl's own `lea` padding (`8D 49 00`, `8D 64 24 00`, `8D 9B`, `8D A4 24`) | 0 | 2062 |
| three nops in a row | 12 | 0 |
| `push imm32` of a small value | 15, against 428 short | 0 |
| `shr reg, 0` | 1 | 0 |
| `66 83 F8` against `66 3D` | 14 against 4 | 1 (at `4027fb`) against 1063 |

The swap goes the same way. Of the 1074 base + index instructions (no scale) in matching functions, none is in rewritten bytes,
and all 17 rewritten ones in drafts differ from cl's, so every one seen is turned round. `CPool::New` has `[edi + esi]` in the 4
of 28 copies that were moved, and `[esi + edi]` in the other 24. `CColStore::LoadCol` shows it in one file: 410690 isn't moved,
has `[eax + edx]` and matches, while 4106d0 is moved and has `[edx + eax]`. Seven of #770's eight functions are moved. Junk after
a `ret` is what was left behind: in all 62 moved functions that have some, it's the same bytes as the cracked exe's at that
address, as the code put back was shorter than what the stub had overwritten.

**Try:** nothing in the source, for what's in those bytes. Compare the two exes at the instruction first: if they differ there, leave it.
At least 25 of the 38 drafts in moved or patched functions differ by these forms alone, among them `RestorePedsWeapons`,
`FindSection`, `GetNextSection`, `CConversations::Clear`, `CVehicleRecording::ShutDown`, `CPool::Delete`'s three
`operator delete`s, `GetDoorStatus` and `cHandlingDataMgr::GetFlyingPointer`. It doesn't cover everything: moved functions can
still be wrong in the usual ways, as 13 more drafts differ further, of which 6 stop on a relocated displacement this count can't
compare. A swap in bytes the two exes share isn't this, see
[a-pointer-defined-after-its-index](2026-11-07-0433-a-pointer-defined-after-its-index-is-the-base.md). Flags aren't worth trying
for these either, as the same source gives both forms.
