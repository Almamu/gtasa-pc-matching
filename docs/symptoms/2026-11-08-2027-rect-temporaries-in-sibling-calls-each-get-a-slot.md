# CRect temporaries in sibling calls each get a slot, named locals share one

Family: locals

**Symptom:** the original's frame holds one `CRect` (16 bytes), which every branch's call is built in, and yours is 0x30 or 0x40
bytes bigger: each `CRect(...)` temporary passed straight to a call in another branch has a slot of its own.

**Try:** a named `CRect rect(...)` in each branch's block, passed to the call. In `CFont::PrintChar` (`718a10`, #304) five calls
to `CSprite2d::AddToBuffer` and `CSprite2d::Draw` with `CRect(...)` arguments gave `sub esp, 0x50` where the original has
`sub esp, 0x20`, and a named local in each block gave `0x20` and the original's slots.
