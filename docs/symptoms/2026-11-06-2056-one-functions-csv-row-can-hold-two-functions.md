# One row of functions.csv can hold two functions

Family: tools

**Symptom:** a function's asm starts with a `jmp` to a `loc_` label a few bytes on, after `nop` padding, and its body
follows: `RwMatrixOrthoNormalize` (`7f1920`, 0x3e0 bytes) is `jmp loc_7f1930` and eleven `nop`s, then the static
`MatrixOrthoNormalize` at `7f1930`, two functions in the SDK's `bamatrix.obj`. A compiled `RwMatrixOrthoNormalize` can't be
compared, as `try-func.py` wants everything after its code to be padding.

**Try:** the row in `config/functions.csv` (and the asm file) has to be split at the `loc_` label, which is a change for the
maintainer, as `verify` doesn't take changes to `functions.csv`. Until then leave both in asm, with the source under
`NONMATCHING` and not recorded.
