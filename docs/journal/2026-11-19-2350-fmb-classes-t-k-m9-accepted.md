# 2026-11-19: fmb, the maintainer's rulings on classes T, K and M9: eight issues' tags become notes

**Done:** the maintainer accepted three classes of fmb's gtasa-windows-matching#16 triage (2026-11-20). One is a code change with the same
tokens; the rest are comments.

- **T, one of equal forms.** Ours is kept, and the note names the alternative that gives the same bytes:
  - sa_modern#1973 (`void **ib = &resEntryHeader->indexBuffer`);
  - sa_modern#2659 (`vecMove.MagnitudeSqr()`);
  - sa_modern#2869 (a struct of two members for the two addresses).
- **K, stand-ins for text neither binary can recover.** Each gets a note like sa_modern#533's `throw()`:
  - sa_modern#1233 (the dead `new` behind the 14th EH state);
  - sa_modern#1038 (the bit of byte 0x429 whose test was optimised away);
  - sa_modern#1075 (`0.10666668f`, in Automobile.cpp and boat.cpp);
  - sa_modern#2679 (the stand-in condition after `return 7`).
- **M9, sa_modern#2678.** Ruling 9 covers a one-column macro's body too.
  - AEPedAudioEntity.cpp's four clamps are now `CLAMP_TO_UNIT(x)`, named under sa_modern#3299's rule with a "real name unknown"
    comment.
  - Its argument isn't bracketed, so each use expands to exactly the old tokens. A bracket would be a scheduler node of
    its own.
