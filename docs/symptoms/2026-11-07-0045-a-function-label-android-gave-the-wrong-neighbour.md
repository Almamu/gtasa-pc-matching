# An asm label can name the neighbour of the function it's on

Family: tools

**Symptom:** `0x734ce0` is labelled `_Z27RpAtomicConvertGeometryToTSP8RpAtomic` but takes two arguments and returns the atomic,
so it's Android's `atomicConvertToTScb`, with the real `RpAtomicConvertGeometryToTS` at `0x734c20` as `sub_734C20`. The function
matches under the right name, but its caller `0x734d30` fails with `?atomicConvertToTScb... went to Z27RpAtomicConvertGeometryToTS`.

**Try:** accept the mislabelled function and everything else, get `build.py --link-only` to `matches`, then accept the caller:
its asm has gone from the map by then, so the name check has nothing to disagree with.
