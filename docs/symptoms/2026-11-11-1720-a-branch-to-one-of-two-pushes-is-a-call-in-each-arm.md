# A branch to one of two pushes is a call in each arm

Family: branches

**Symptom:** a call's last argument is pushed from a branch, `je l1` / `push 1` / `jmp l2` / `l1: push edi` / `l2: push
edx ...` / `call`, with the rest of the pushes after the join. One call written with a `?:` for that argument gives a
branchless `neg` / `sbb` / `and` instead. Seen in `_rwD3D9CameraEndUpdate` (`7f98d0`), whose StretchRect filter is
D3DTEXF_POINT or D3DTEXF_NONE depending on the device's caps.

**Try:** an `if`/`else` with the whole call in each arm, differing only in that argument. cl cross-jumps the two calls'
identical tails back to the push that differs, which is the branch. `_rwD3D9CameraEndUpdate` then matched. The same
filter set in a local by an `if`/`else`, with one call after it, didn't match.
