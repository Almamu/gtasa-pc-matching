# A global whose initialiser cl folds into data still gets its constructor's copy

Family: classes

**Symptom:** a lone constructor-shaped copy (`mov eax, ecx; mov dword ptr [eax + N], 0; ret`) sits among a file's inline
copies, yet no static initialiser in the exe references the global it would build: the file left the global undefined
because "its dynamic initialiser would have nowhere to go".

**Try:** define the global as Android does. When the class's constructor is inline and only stores constants, cl 13 turns
the initialiser into zero data (no `_$E` for it, so nothing is set aside or needs a slot) but still writes the
constructor's COMDAT copy, in the template's declaration order (constructor before the members the file uses).
`CStack<int, 16> CMemoryMgr::m_idStack;` in MemoryMgr.cpp brought out `CStack<int, 16>::CStack()` at `72f5d0`, just ahead of
`push`/`pop`, with no initialiser added to the object.
