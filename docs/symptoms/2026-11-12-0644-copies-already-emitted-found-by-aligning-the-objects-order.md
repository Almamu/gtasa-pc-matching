# Copies an object already emits, found by aligning its order with the original's

Family: tools

**Symptom:** a long run of untried getters and setters (`mov eax, [ecx + 14h] / ret`, `lea eax, [ecx + 18h] / ret`...) sits
among matched copies of one file, filed under another chunk, and nothing names them: EventHandler.cpp's event getters
(`4b7e80`-`4b8b60`, filed under Events.cpp), AEPedSpeechAudioEntity.cpp's `CAEPedSpeechSlot` accessors (`4e3330`-`4e34b0`,
filed under AEPedAudioEntity.cpp), setpieces.cpp's `CSetPiece` getters (`499240`-`499360`, filed under script9.cpp).

**Try:** most were already in the emitting file's object, in the original's order. Take the matched slots whose symbol the
object defines as anchors; between two anchors, the object's functions not accepted anywhere must map one per untried slot,
in order, with equal bytes (relocations masked). Where exactly one such mapping exists, each slot's name is that function's:
`/home/owner/.cache/gtasa-pc/helpers/nunt4/align.py <object> <lo> <hi>` prints it, and `sweep2.py` runs it over every
`build/src/*.obj`. About 130 of round nunt4's 165 copies matched this way, a few after a source change brought out the
missing one (Android's `HasDrowned()` read in ComputeDeadPedResponse, Android's explicit `~CAEPedSpeechAudioEntity() {}`). Check that no object
with a lower address range also defines the name (`whodef.py`): the first object's copy is the one the original kept.
Two copies of one COMDAT can't both be accepted (`multiple definition` at link): Game.cpp's `_Ptr_cat<const CTask *>`
(`53c4e0`) stays in asm because PedAttractor.cpp's is accepted at `5e9f10`.
