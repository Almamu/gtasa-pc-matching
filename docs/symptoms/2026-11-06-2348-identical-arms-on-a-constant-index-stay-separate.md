# Identical arms on a constant index stay separate

Family: flow

**Symptom:** a test of a loop index against two constants, each followed by its own load of the same array at a constant
offset, and a shared tail after them: `cmp edi, 3; jne; fld [esi+68h]; jmp L; cmp edi, ebp; jne; fld [esi+64h]; jmp L;
call ...; fdivr [esi+edi*4+5Ch]; L:`. A single `if (t != 2 && t != 3)`, an `||`, a `switch` with two shared cases or a
ternary all give one load ahead of the tests and a different frame.

**Try:** an `if`/`else if` chain whose arms say the same thing, in the order the compares come: `if (t == eMoveSpeed) val =
m_fSmoothedValues[t]; else if (t == eNumStreamingRequests) val = m_fSmoothedValues[t]; else val = m_fSmoothedValues[t] /
...;` cl propagates the constant into each arm's index and keeps them apart (`CLoadMonitor::EndFrame`, 0x53D0B0, #159).
