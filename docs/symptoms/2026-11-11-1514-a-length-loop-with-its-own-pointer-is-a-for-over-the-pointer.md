# A length loop that keeps its pointer apart from the counter is a for over the pointer

Family: loops

**Symptom:** a string is measured with a pointer and a counter that step side by side (`inc ecx; ... cmp [eax + 1], 0`),
where a `while (*p != 0) { p++; len++; }` folds the pointer into the counter (`[len + string + 1]`). Seen in
`CMessages::InsertNumberInString` (`69de90`, #707), whose match had been an `if` round a `do`/`while`.

**Try:** a `for` that sets the pointer and steps it, with the counter in the body:
`OriginalStringLength = 0; for (pCurrChar = pOriginalString; *pCurrChar != 0; pCurrChar++) OriginalStringLength++;`.
That matched. The same with `pCurrChar = pOriginalString;` as a statement after the counter's (`for (; ...)`) matched too,
but set before the counter it's 11 bytes off, and both increments in the `for` (`pCurrChar++, OriginalStringLength++`) or
`while (*pCurrChar++ != 0)` were 2 bytes off.
