# A draft that `try-func.py --all` says matches can need a draft callee's body

Family: tools

**Symptom:** `try-func.py --all` prints `matches` for a draft, but with its `#ifdef NONMATCHING` taken away `--accept`
says `DIFFERS`. `--all` compiles drafts with every other draft in the file, so the callee's body is there. Without it the
frame or the stack slots move: `CRadar::ShowRadarTrace` (583f40) had `sub esp, 0x14` for the original's `0x18`, and
`CBulletTraces::AddTrace` (`sub_726af0`) had its stack slots in another order. Each calls a draft that comes before it in
the file: `CRadar::LimitToMap` (583350, which `ShowRadarTraceWithHeight` calls too) and the other `AddTrace` (723750).
The comments on all three still described differences from before.

**Try:** take the callee's body out of `#ifdef NONMATCHING` as well, leaving it recorded as a draft, as
[decompiling.md](../decompiling.md) says for `CShadows::StoreStaticShadow`. All three then matched and were accepted. To
find these drafts, keep the `--all` output and compare its `matches` lines with the `nonmatching` rows in
`config/matched`.
