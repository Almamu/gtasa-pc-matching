# An unaliased C global makes .bss overlap _TEXT_HA

Family: tools

**Symptom:** after adding a RenderWare `.c` file whose globals' asm labels have no row in `config/aliases/` yet, before
anything in it is accepted, `build.py` fails with `section _TEXT_HA VMA [00c9e000,...] overlaps section .bss VMA
[008e4000,00c9e00b]`: the uninitialised global (here `RwMatFXInfo MatFXInfo`, 12 bytes) was linked as a new one at the
end of `.bss`. `try-func.py --accept` then refuses, as the link failed.

**Try:** add the rows by hand first, as `try-func.py` lists them (`_MatFXInfo,unk_c9ab74 + 4` where no label starts at the
global, and `__local_<file>__<name>,<label>` for a `static`), then `build.py --link-only` ends in `matches` and accepting
works (#382).
