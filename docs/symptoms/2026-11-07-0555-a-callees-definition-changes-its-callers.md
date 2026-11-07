# Putting a callee under NONMATCHING can break its callers

Family: calls

**Symptom:** functions that matched stop matching, in registers and with fewer bytes, when a function they call is moved into
`#ifdef NONMATCHING`, though they don't inline it. `CTaskInteriorBeInHouse::CreateNextSubTask` and `CreateFirstSubTask` went
from `0 failed` to 0x24 bytes short once `GetInfoForPedToUse` left the matching build, as `cl` uses what it knows of a
function defined in the file for its callers.

**Try:** leave the draft outside `#ifdef NONMATCHING`, with a comment saying why. It compiles and isn't placed, as anything in
a file that `config/matched/` doesn't list as matching isn't linked, and `--draft` records it the same way.
