# A byte compared with -1 is kept, though it's never true

Family: flow

**Symptom:** `movzx eax, bl` then `cmp eax, -1` / `jne`, a test that can't succeed, with the unreachable arm compiled after
it. `FurnitureSubGroup_c::GetFurniture` and `GetRandomId` (`590ee0`, `590fd0`) do this with their `uint8 rating`, where
Android has `rating == 255`.

**Try:** `if (rating == -1)` with the parameter `uint8`: the `int` promotion makes it never true, and `cl` 13 still emits the
compare and the arm. Both matched that way. `(uint8)-1` or `255` would compare with 0xff.
