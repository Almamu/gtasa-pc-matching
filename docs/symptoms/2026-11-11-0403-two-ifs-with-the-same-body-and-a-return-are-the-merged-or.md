# Two `if`s with the same body and a `return` give the `||` layout that `||` doesn't

Family: flow

**Symptom:** `cmp ecx, 'D'; je L; cmp ecx, 'A'; jne next; L: body; ret`, the usual shape of `if (c == 'D' || c == 'A')`,
in a chain of tests that each end the function (`HandleKeyUp`, 7443c0). Written as `||` (with `else if` or with a
`return` in each), cl puts every pair's body out of line after the last test (`cmp D; je far; cmp A; je far`), 0x20
bytes longer. As two `else if`s with the same body, the bodies merge the other way round (`cmp D; jne X; body; X: cmp A;
je body`).

**Try:** one `if` per value, each with its own copy of the body and a `return`, and no `else`:
`if (c == 'D') { pad1->PCTempKeyState.LeftStickX = 0; return rsEVENTPROCESSED; } if (c == 'A') { ...same...; return ...; }`
matched, the copies merging into the first test's `je`. `HandleKeyDown` (743df0), where no two bodies are the same,
matches written either way.
