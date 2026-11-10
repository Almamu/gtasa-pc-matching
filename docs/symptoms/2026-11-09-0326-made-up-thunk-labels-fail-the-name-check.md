# An initialiser fails the name check on its atexit function's label

Family: tools

**Symptom:** an initialiser compares byte for byte but `try-func.py` reports `DIFFERS` with `+19: _$E2 went to
font_cpp_dtor`: the asm label of the `.text$yd` function it hands to `atexit` is a made-up name (`font_cpp_dtor` for
`CFont::Sprite`'s at `856b40`, `WeaponInfo_Dtor` for `aWeaponInfo`'s at `856c60`), which the check takes for a real name
that `cl`'s `_$E<n>` doesn't agree with. Accepting the `atexit` function first doesn't help.

**Try:** rename the label to its placeholder, `sub_<address>`, in the initialiser's asm file and in the unit's
`config/labels` row, run `build.py`, then accept. Both matched like that (#383).

**Fixed:** accepting the `atexit` function first is enough now: a reference to a function recorded under the same key
passes the name check whatever its label. No rename is needed.
