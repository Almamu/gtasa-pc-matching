# Wrapping a function in NONMATCHING can undo another's match

Family: calls

**Symptom:** after moving a function into `#ifdef NONMATCHING`, `try-func.py src/...` reports a recorded function that matched
minutes before: `?RemoveScript@CStreaming@@SAXH@Z isn't in src/Game/Renderer/streaming.cpp`, and `CStreaming::InitImageList` at
`0x3c` bytes against `0xf0`.

`RemoveScript` is an inline of the header, and its out-of-line copy was only emitted because `CStreaming::ReInit` called it,
so it went with `ReInit`. `InitImageList` inlined `AddImageToList` twice, and a function under `#ifdef` isn't there to inline.

**Try:** leave those two out of the `#ifdef`, unrecorded, with a comment saying why. A function that isn't recorded isn't linked,
so it does no harm there, and its asm stays. Run `try-func.py SOURCE` with no address after wrapping, as it rechecks what's
recorded for that file.
