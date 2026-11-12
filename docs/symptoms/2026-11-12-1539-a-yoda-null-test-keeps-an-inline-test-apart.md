# A Yoda NULL test keeps an inline's test apart

Family: flow

**Symptom:** a loop calls an inline test (`r.IsVacant()`: `m_pEvent == NULL && m_pTask == NULL && m_pPed == NULL`) and
then tests one of the same members again (`if (r.m_pPed == NULL)`). The original keeps the first member in a register
for a later test but compares `m_pPed` twice (`cmp [m_pPed], edi` in the inline, then `mov eax, [m_pPed]`). With both
reads through `r`, cl merges the two `m_pPed == NULL` tests and moves the flush block (18 off); with the inline
called on the array element instead, nothing merges but `m_pEvent` is loaded twice (3 off).

**Try:** write the later test the other way round, `if (NULL == r.m_pPed)`. cl then doesn't treat it as the inline's
test, so it isn't merged, while the plain member loads are still shared. Matched `CPedScriptedTaskRecord::Process`
(6085e0) as Android writes it otherwise. Android has 14 `(NULL == x)` tests, so the form is the original authors'.
