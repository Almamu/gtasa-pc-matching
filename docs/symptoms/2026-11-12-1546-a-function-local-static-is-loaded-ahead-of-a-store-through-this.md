# A function-local static is loaded ahead of a store through `this`

Family: data

**Symptom:** the original loads a `.data` value (`mov eax, [unk_8c8134]`) before an unrelated store through `this` that
the source has first (`ScratchSound.SetEnvironment(0x86); ScratchSound.SetRollOffFactor(unk_8c8134);`), and ours loads
it after the store. Neither order of the two statements, member stores, a local, nor declaring the global `const` moves
it.

**Try:** make the value a function-local `static float` (`static float fRollOffFactor = 3.5f;`, Android's constant).
cl knows no store through a pointer can change a local static whose address isn't taken, so it may hoist the load; it
can't assume that for an `extern` global. `CAEPedlessSpeechAudioEntity::PlayLoadedSound` (4e6380) matched, and
`--accept` aliased the statics to the asm's labels. When only a `.data` constant's load position is off, try this
before reordering statements.
