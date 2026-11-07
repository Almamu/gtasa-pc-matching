# A preset result and a break give the early mov eax

Family: flow

**Symptom:** a search loop's function loads its "not found" value into `eax` before the loop (`or edx, -1` / `mov eax,
edx`), and the loop's exit just pops and returns, while ours returns from inside the loop and loads -1 at the end.
`CScripted2dEffects::AddScripted2DEffect` (`6fa7c0`, #95), where Android has `return i2dEffectID;` inside the loop and
`return -1;` after it.

**Try:** one result variable set to the not-found value at its declaration, `break` where the loop returns, and one
`return` after the loop. The found branch then still ends in its own `mov eax, esi` / `ret`, as in the original.
