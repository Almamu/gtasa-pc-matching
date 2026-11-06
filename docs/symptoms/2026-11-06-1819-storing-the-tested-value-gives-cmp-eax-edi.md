# Storing the tested value gives cmp eax, edi

Family: flow

**Symptom:** a call's result is tested with `cmp eax, edi`, where `edi` is the 0 the function keeps for its zero stores, and
the store in the `if` is `mov [global], edi`; cl gives `test eax, eax` for the same code (same length, 2 bytes differ).
Seen in `RxPipelineExecute` (`805710`, #372), written as Android has it:
`if (!exitCode) _rxExecCtxGlobal.exitCode = FALSE;`.

**Try:** store the tested value itself, `if (!exitCode) _rxExecCtxGlobal.exitCode = exitCode;`, which matched. The type of
the local, `== FALSE` for `!`, or testing the call directly changed nothing. It's a FAKEMATCH (#446), as Android stores
`FALSE`.
