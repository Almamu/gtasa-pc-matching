# A NULL result declared before the pointer it guards

Family: locals

**Symptom:** a function that returns a pointer it only sets inside an `if` has `xor eax, eax` before the test and pushes `ebx`
inside the `if`, where Android's form (`if (p) { ...; return pNew; } return NULL;`) pushes it at the top and gives each return
its own epilogue. Seen in `CStreamedScripts::StartNewStreamedScript` (`470890`).

**Try:** one result, `CRunningScript *pNewOne = NULL;` returned at the end, gives the original's shape. Where it's declared
then picks the register for the index's `shl`: after `pStartOfStreamedScript` it's `eax`, and declared first it's `edx`, as
the original has. What's left there is a base and index turned round by the copy protection, so it stays a draft.
