# A loop step written before the call in each `continue` arm

Family: loops

**Symptom:** a list walk where the original copies the next pointer into the loop pointer (`mov esi, ebp`) just before
the call in each arm that ends in `continue`, then jumps past the shared copy at the loop's end; cl puts one shared copy
after the loop test (`cmp ebp, end; mov edi, ebp`), and the loop pointer and the index have each other's registers
(esi/edi) through the whole function.

**Try:** Android's `while` loop with `pRequest = pNextRequest;` written in every arm, and in the arms that call something
before continuing, write it BEFORE the call (`pRequest = pNextRequest; RequestModel(...); continue;`). Steps after the
calls (Android's order) were 415 bytes off, a `for` loop 326; steps before the calls matched
`CStreaming::GetNextFileOnCd` (408e20).
