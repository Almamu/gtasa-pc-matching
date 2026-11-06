# A local copy of a pointer parameter loads before the loop's first test

Family: locals

**Symptom:** the original loads a loop's pointer parameter into a register after the `jle` that skips the loop, and this
loads it before the `jle` (`mov edi, [esp + 14h]` moved up a few bytes). Seen in `CNetworkPC::RecvBytes` (`59cd10`, #202).

**Try:** advance the parameter itself (`buffer = (char *)buffer + received;`) instead of a `char *data = (char *)buffer;`
local declared before the loop: the load then comes after the test, as in the original.
