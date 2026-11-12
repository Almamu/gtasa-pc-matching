# Batched variant compiles change VC6's inlining of static helpers

Family: tools

**Symptom:** a variant search that compiles many renamed copies of a function in one file (one try-func run for
hundreds of variants, each disassembled from the object) scores a function very differently from the same text
compiled alone, when the function calls `static` helpers that VC6 inlines.

**Try:** VC6 decides inlining by the helper's callers in the file, so extra copies of the caller change it. For such
functions compile one variant at a time in place of the original (or give each copy its own renamed copy of the
helpers). Functions without static callees batch safely: whole-function batches of a few hundred variants per compile
found most of the rw5a matches. The runner (batch.py: run, run_inplace) is in
`/home/owner/.cache/gtasa-pc/helpers/rw5a/`.
