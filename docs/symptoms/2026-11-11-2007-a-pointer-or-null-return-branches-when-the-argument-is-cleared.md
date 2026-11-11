# A pointer-or-NULL return branches when the argument is cleared

Family: branches

**Symptom:** a function returns NULL when a test fails and its pointer argument otherwise. The original tests and
branches, `test eax, eax` / `jne` to `mov eax, [esp + 4]` / `ret`, the failure path returning the call's own 0, where
cl 13 gives `neg eax` / `sbb eax, eax` / `and eax, ecx`. Seen in `AnimOpen` (`7cccd0`, rtanim.c),
`RwEngineGetSubSystemInfo` (`7f2c30`) and `RwEngineGetVideoModeInfo` (`7f2cf0`, badevice.c), all three written in
Android's source as `if (!ok) return NULL; return arg;`.

**Try:** clear the argument in the `if` and return it once: `if (!ok) arg = NULL; return arg;`. All three matched.
`if (ok) return arg; return NULL;`, an `if`/`else` with a return in each arm, a result local set in the `if` and
returning the NULL itself kept cl's `neg` / `sbb` / `and`.

**Also:** the SDK's own `HAnimOpen` and `UVAnimOpen` are written this way in Android's source too (`instance = NULL;`),
and match. That's evidence the SDK's authors wrote this idiom, so it isn't a FAKEMATCH (#1811 closed): Android's
`return NULL` in these three is the less faithful form. The
lever doesn't carry over to an `if`/`else` of two byte stores (`D3D9ConvA1R5G5B5ToR8G8B8A8`'s alpha), which cl still
makes branchless however the stores are placed.
