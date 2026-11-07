# cl shares a volatile local's slot with a local whose life starts after it

Family: locals

**Symptom:** in a function with `setjmp` (so an ebp frame and volatile locals), the original keeps a volatile local in a
slot of its own, and `cl` 13 puts it in the slot of a local that's first assigned after the volatile one's last use, with
one slot of the frame left unused: `RtPNGImageWrite` (`7cf600`) keeps `width` at `[ebp - 0x28]` and `palette` at
`[ebp - 0x20]`; `cl` had both at `[ebp - 0x20]`. Declaration order changed only the order of the initial stores.

**Try:** an initialiser on the later local (`png_colorp palette = NULL;`) makes their lives overlap: no code comes of it,
as the store is dead, and `cl` gives `width` its own slot. The function is a draft for another byte (#355).
