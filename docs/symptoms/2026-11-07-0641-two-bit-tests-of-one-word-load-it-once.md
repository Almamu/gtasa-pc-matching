# Two tests of one word's bits load it into ax

Family: flow

**Symptom:** `mov ax, word ptr [ecx + 4]; test ah, 0xc0`, where `if (p->m_type & 0xc000)` gives `test byte ptr [ecx + 5], 0xc0`, and
a local or a cast gives something further off.

**Try:** the bits as two tests, which cl merges into one mask on the loaded word:

```cpp
if (m_fxInfoPtrs[i]->m_type & 0x4000 || m_fxInfoPtrs[i]->m_type & 0x8000)
```

Seen in `FxInfoManager_c::ProcessRenderInfo`.
