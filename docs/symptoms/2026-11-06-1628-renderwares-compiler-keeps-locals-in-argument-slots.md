# RenderWare's compiler keeps locals in argument slots

Family: locals

**Symptom:** a RenderWare function matches except for its frame: the original has a local in the stack slot of an argument
it has already loaded into a register, so its other locals sit lower, and `cl` gives that local a slot of its own.
`_rpMaterialChunkInfoRead` keeps `size` in `stream`'s slot (`lea eax, [esp + 0xc]` straight after `push esi`) where `cl`
adds a `push ecx`, and `RpMaterialStreamRead` keeps the inlined `RpMaterialCreate`'s color in `stream`'s slot
(`[esp + 0x3c]`), which moves `version`, `size` and the `RwError` down by 8 bytes. The SDK's `bamateri.obj` (48 build 9044)
has the game's bytes for both (#339). `RwRasterRead` in #425 is likely the same thing.

**Try:** nothing found: it's that compiler's frame layout, so the function stays a draft with a comment saying so.
