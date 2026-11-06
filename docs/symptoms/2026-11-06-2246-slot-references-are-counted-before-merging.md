# Frame slot references are counted before code is merged

Family: locals

**Symptom:** the use counts you read from the asm predict the wrong slot order: a local with fewer references in the final
code sits below one with more.

**Try:** Count what the source says, not the asm. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `int p, q;
take(&p); take(&p); take(&q); take(&p); q = 1; if (k) one(); else two(); take(&q);` puts p lowest. Moving the store into the
arms, `if (k) { q = 1; one(); } else { q = 1; two(); }`, puts q lowest, though it's hoisted and the final code has one store
to q either way. A loop adds nothing: `take(&p); take(&p); take(&q); for (...) take(&q);` counts two each and p stays lowest.
