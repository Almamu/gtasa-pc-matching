# Two cases cl merges into one block still decide, by their place, which copy a third case keeps

Family: flow

**Symptom:** a switch with two case groups whose bodies are identical (cl lays them out as one block, so the asm shows
only one) and a third case with two `if` arms that each end in the same store and return. The original's second arm
jumps back to the FIRST arm's copy of the store; ours sends both arms to the second copy. Only two jump targets differ.
`CAEPedAudioEntity::UpdateParameters` (4e1180): the swim wake's fade-out (MAX) and fade-in (MIN) both end in
`SetEmittedVolume(...)`; the draft had both hit groups first and the swim wake last. Nothing inside the case moved it:
one store after the arms, a flag set by the arms and tested once, the arms the other way round, `return`/`break`
after either store, every operand order of the three tests.

**Try:** the case order of Android's source, even where the asm can't show it: Android puts the swim wake between the
jacked-car group and the hit group, and with that order the function matched. When identical cases have merged, the
asm's layout no longer tells you where the second one was, so try every position of each merged case.
