# `or edx, -1` shared by two tests can be two statements, not a nested `if`

Family: flow

**Symptom:** `CTaskComplexPlayHandSignalAnim::CreateFirstSubTask` has `mov eax, dword ptr [esi + 0xc] / or edx, -1 / cmp eax, edx`
and tests against `edx` again after a call to a function earlier in the file, where ours has `cmp dword ptr [esi + 0xc], -1`
and `cmp eax, -1`. Android nests the second test inside the first.

**Try:** two `if`s one after the other, the second outside the first:

```cpp
if (m_animId == (AnimationId)-1)
    m_animId = GetAnimIdForPed(pPed);
if (m_animId == (AnimationId)-1)
    return NULL;
```

With the nested form, a local copy, a `const` local for the constant, an assignment inside the condition and `&&` did not match.
