# VC6: a case whose result goes through one return saves its register in that case only

Family: locals

**Symptom:** the original pushes a callee-saved register (edi) only inside one `switch` case and pops it before that
case's returns, where VC6 pushes it with the others on entry. Old notes put this down to the SDK compiler's register
saving (#425). Seen in `RwStreamSkip` (7ecd00, 184 bytes off): the file case keeps `fp` in edi.

**Try:** give the case a result local, set in an if/else, and return it once
(`if (RwFseek(...)) { ...; result = NULL; } else { result = stream; } return result;`) instead of a `return` in each
branch. VC6 then saves edi in the case as the original does; that matched `RwStreamSkip`. It was found with an inlined
static helper holding the case's code (which gives the same bytes), then written without the helper.
