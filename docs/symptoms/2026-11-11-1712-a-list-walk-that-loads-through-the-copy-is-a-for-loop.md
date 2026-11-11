# A list walk that loads through the new copy is a for loop

Family: loops

**Symptom:** a rotated search loop copies the next pointer and then loads through the copy, `mov edx, eax` / `mov eax,
[edx + 9ch]` / `cmp eax, ecx` / `jne`, where yours loads through the register it copied from, `mov eax, [eax + 9ch]`.
One byte off. Seen in baframe.c's `rwFrameRemoveChildMacro` (`RwFrameRemoveChild`, `7f0cd0`, and five more functions
that have it), written `while ((_next = _cur->next) != child) _cur = _next;`.

**Try:** a `for` with the step in its header: `for (; _cur->next != child; _cur = _cur->next) { }`. All six matched. A
`for (;;)` with the test and a `break` in the body, and `_next` loaded before a `while`, kept the one byte; a
do/while over a trailing pointer and a pointer to the link were further off.

**Also:** in the same file, the hand-written first level of `rwSetHierarchyRoot(child, parent->root)` needs the root in
a local, as the inlined call's argument would be (`root = parent->root; child->root = root;` and `root` passed to the
calls): with `child->root` passed instead, cl reloads it after each call.
