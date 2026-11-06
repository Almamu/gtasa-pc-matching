# A draft can fail try-func.py --all

Family: tools

**Symptom:** `try-func.py --all` fails on a function that matches on its own, with `__rwerror goes to 8088d0, and to
4507dd44 from another function`. `--all` checks that each name goes to one address everywhere, drafts included, in address
order. A draft whose code is a different length before a call reads its target at the wrong offset, and if it comes before
the accepted function it gets in first (`RwV2dNormalize`'s 2-byte longer float test, before `_rwVectorOpen`).

**Try:** read the draft's listing: its references should go where the asm's do. Here fixing the float test (#358) put
the call back in place. Otherwise the targets of a draft are worth nothing, and `--all` still fails.
