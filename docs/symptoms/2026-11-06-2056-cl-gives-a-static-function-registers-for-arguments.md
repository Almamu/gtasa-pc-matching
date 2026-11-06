# cl gives a static function registers for its arguments

Family: calls

**Symptom:** a `static` helper that the original calls with its arguments pushed (`push esi`, `push edi`, `call`, `add
esp, 8`) compiles to a function that reads them from registers it never loads (`fld dword ptr [esi]` first thing, or `push
ecx` / `fld [ecx + 0x14]` with `eax` as the destination), and its callers pass them in those registers or tail-jump to it.
cl 13.00.9466 at `/O2 /G5` picks a convention of its own for a `static` function that's only called. Seen in `bamatrix.c`
(#362): `MatrixQueryRotateDegenerateUnitAxis` took `esi` and `edi`, `MatrixInvertGeneric` `eax` and `ecx`. The SDK's own
`bamatrix.obj` (48 build 9044) has them `static` (storage class 3) and still passes them on the stack. An explicit
`__cdecl` on the `static` definition changed nothing.

**Try:** make the function external. `MatrixQueryRotateDegenerateUnitAxis` then matched byte for byte. It's a FAKEMATCH
when the original's is `static` (#457).
