# A memset of a big local can align the frame

Family: locals

**Symptom:** yours starts `push ebp / mov ebp, esp / and esp, 0FFFFFFF8h` and reserves 8 bytes more than the original,
whose frame is a plain `sub esp`. The code after it is the same with every stack offset moved. Seen in
`_rwCPUGetOSName` (`80dd90`, cpuext.c, #380), whose only local is an `OSVERSIONINFOEX` (0x9c bytes) cleared with
`memset` (`rep stosd` of 0x27 dwords).

**Seen**, in test files with cl 13 at `/O2`, with or without `/G5`:

- `OSVERSIONINFOEX o; o.dwOSVersionInfoSize = sizeof(o); return g(&o);` with no `memset`: not aligned. The same goes for
  `OSVERSIONINFO`, a `char[128]` and a struct of 39 `DWORD`s.
- The same struct cleared with `memset(&o, 0, sizeof(o))`, then passed to a call and a field read after it: aligned.
  This held for `OSVERSIONINFOEX`, a struct of 39 `DWORD`s, a plain `unsigned long[39]`, and `memset(&o, 0, 64)` of the
  struct, and even when the function reads nothing back.
- One that wasn't: `memset`, `GetVersionEx`, an early `return 0`, then `n[0] = o.szCSDVersion[1]; return 1;` kept a
  plain `sub esp, 9Ch`. Reading `wServicePackMajor`, `wSuiteMask` or `wProductType` in its place aligned it.

**Try:** nothing found yet. It isn't the `/G5` that RenderWare is built with. The SDK's compiler (48 build 9044) has the
plain frame, so `_rwCPUGetOSName` stays a draft.
