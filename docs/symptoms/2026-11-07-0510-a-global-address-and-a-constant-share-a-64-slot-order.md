# A global's address and a constant share a 64-slot order

Family: locals

**Symptom:** a function's registers swap when a header changes, even one that has nothing to do with it, and no change to the
function brings them back. `CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue` (#693) swaps eax and ecx, for 70 bytes,
with the `add` scheduled one store earlier. Preprocessed and with `struct Dn;` lines added, it swaps for 15 of every 64 counts,
at 22 to 36, 86 to 100, 150 to 164 and so on: the period is exactly 64. Variables, declarations and forward declarations each
count as one; a class or an inline counts as more, so their pattern looks random. Only lines ahead of
`extern "C" CAudioEngine AudioEngine;` count: 64 more after it, ahead of the file's own globals or ahead of the function, changed
nothing, so the loaded globals' own numbers don't matter. The function's one other link to that symbol is `mov ecx, OFFSET
_AudioEngine` for the call with the constant 48. Changing that 48 to 40 or 56 moved the start of the window by 8 either way and
left its end alone (the window becomes 14 to 36, or 30 to 36), and 1 gave 37 to 41, while another float argument changed nothing. So the address and the constant are kept in some order
of 64 slots, the address's slot coming from a number the compiler gives symbols as it declares them. Of the 27 functions and
drafts in that file, this is the only one that moves at any of the 64 values.

**Try:** declare the symbol ahead of every include, so that nothing can come before it: `extern "C" class CAudioEngine
AudioEngine;` on the file's first line stopped it for all 64 values at each of two positions, ahead of everything and ahead of
AudioEngine.h's own declaration. It's a FAKEMATCH, as the original would just have included the header (#802). To test
one of these, run `cl /EP` on the file, compile with `/FAs`, and add 64 `struct Dn;` lines one by one: a period of 64 means this,
and bisecting where one more line changes the outcome finds the symbol. It can't be seen in a single compile, so a function
that swaps registers with no reason in its source is worth this test before more tries.
