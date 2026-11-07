# `delete` without a null test of its own

Family: locals

**Symptom:** a register the delete needs (`edi` for the pointer) is pushed after the branch that skips it, while the
original pushes it before: `cmp al, bl; push edi; mov [esi + 11h], bl; je` against cl's `cmp al, bl; mov [esi + 11h], bl;
je; push edi`. Seen in `CAEStreamThread::Stop` (`4f1590`) written as Android has it, `if (m_bInitialised) { if
(m_pTrackLoader) delete m_pTrackLoader; }`, and the same with the two tests joined by `&&`.

**Try:** leave the null test to `delete`: `if (m_bInitialised) delete m_pTrackLoader;` gives the same `cmp edi, ebx; je`
and the push before the first branch, and matched (#133).
