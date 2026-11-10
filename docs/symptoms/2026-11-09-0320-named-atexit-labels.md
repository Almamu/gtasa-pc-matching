# An initialiser fails the name check on its atexit function's label

Family: tools

**Symptom:** `try-func.py` reports `DIFFERS` with only `+b: _$E17 went to ModelWeapData__destructor` for an
initialiser whose bytes are right: the asm's `.text$yd` function it hands to `atexit` has a name-like label
(`ModelWeapData__destructor` at `856280`, `deinit_MatrixLinkList` at `856490`, and `_ZN20CAEStreamTransformerD2Ev` at
`856320`, which is really a bare `ret`), where the compiled code refers to its own `_$E<n>`.

**Try:** accept the `.text$yd` function first (`_$Ed[global]`, which matches under any label), then rename the label to
`sub_<address>` in the initialiser's asm and the unit's `config/labels` row, run `build.py`, and accept the initialiser.
That's what ModelInfo.cpp's `84bc90`, Placeable.cpp's `84e300` and AEDataStream.cpp's `84c500` needed (#383).

**Fixed:** the name check takes a reference to an `atexit` function whose label has the global's name or its class's
(`_ZN8CIdleCamD2Ev` for `gIdleCam`'s, `84d720`), and once the `atexit` function is accepted, any label, as a function
recorded under the same key is that function. A label with neither in it, like `deinit_MatrixLinkList`, still fails
until then.
