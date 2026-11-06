# A draft's wrong targets fail other files' functions

Family: tools

**Symptom:** after recording drafts with `--draft`, `try-func.py --all` fails dozens of accepted functions in files that
come after it, with `_RwEngineInstance goes to c97b24, and to 5700c97b from another function` (and `_RwErrorSet`,
`__rwerror`). `--all` adds every row's targets to the name check before it skips a draft's problems, so a draft whose
code is shifted (`addNativeTextureSize` has `cl`'s `push ecx` in front, `RwTextureStreamRead` is 0x1c bytes short) reads
bytes beside the real reference, and that address wins for every function checked after it. All six of `babintex`'s new
drafts did this (#370).

**Try:** check `--all`'s summary for `from another function` after recording a draft. If a draft's listing has targets
like `unk_cb0508 + 1446364275`, leave its row out of `config/matched/` (and its rows out of `config/labels/`) until the tools leave drafts out
of the name check. In C, don't keep such code under `#ifdef NONMATCHING`: compiled but not placed, it's defined twice
in the `--nonmatching` link (`multiple definition of 'writeNativeTexture'`), as its name is its asm label's. `babintex.c`
keeps it under `#if 0`, with a comment saying why.
