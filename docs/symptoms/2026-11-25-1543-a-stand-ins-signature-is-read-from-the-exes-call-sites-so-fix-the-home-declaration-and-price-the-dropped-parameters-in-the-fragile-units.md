# A stand-in's signature is read from the exe's call sites, so fix the home declaration and price the dropped parameters in the fragile units

Family: tools

**Symptom:** a `.cpp` declares a local stand-in class or prototype for a function whose home header has another
signature (Main.cpp's `class CShadows` stand-in, Renderer.cpp's `class CHeli`, both FAKEMATCH #4061), because the call
the original makes doesn't fit the home's declaration. Android's signature is mobile's, and the body may not say
(a bare `ret`, or a parameter it never reads).

**Try:** read the signature off the exe's calls. l61 (2026-11-25; `~/.cache/gtasa-pc/fm/l61/k/calls.py` prints every
`call` to an address with 16 bytes before it and 7 after):

- the pushes before the call, with the `add esp` or a deferred pop, give the parameter count;
- a `mov ecx, ...` or `lea ecx, ...` gives a member function; none gives a static.

Then put that signature in the home header, include it, and drop the stand-in. The definition's decorated name changes
(`QAEXXZ` for a member, `SAXXZ` for a static), so its config/matched row has to follow, as docs/decompiling.md's tools
table says for any signature change (its `undefined reference to '?m_CurrentStoredValue...` row). Edit the name column,
or re-accept the function with the new name: aud61 ran `try-func.py src/Game/Vehicles/Heli.cpp 6c4750 --symbol
'?SpecialHeliPreRender@CHeli@@SAXXZ' --accept` on main and got exactly the landed row, with no diff. The caller's alias
row usually has the new name already, since try-func wrote it for the stand-in. Price the header change with il-dump
on Camera.cpp first: a removed parameter is -1 per declaration in every reader, and static against member is 0.

- **CHeli::SpecialHeliPreRender** (6c4750): its only call (5539fc, in CRenderer::PreRender) sets no `ecx` and the
  body is a bare `ret`, so it is static. aud61 checked the other way in: a `je` from 5539d9 reaches the call too, and
  the last `ecx` write ahead of it is in an earlier virtual-call loop, dead by then. #4143 made it static in Heli.h
  (Heli.h:102-103), included Heli.h in Renderer.cpp (Renderer.cpp:37) and renamed the matched row from `QAEXXZ` to
  `SAXXZ` (config/matched/Game/Vehicles/Heli.csv:17): 0 on Camera's keys. Renderer.csv's alias row already had the
  static name.
- **CShadows** (Main.cpp): the calls at 53dde4, 53ddf2, 53e0c3 and 53e0c8 push nothing and the bodies don't read the
  bool Android passes (`true`/`false`), so PC's has no parameter. Fixing Shadows.h and Shadows.cpp gives 0 failed
  everywhere but Camera 51a740: the dropped parameter is -2 on gHandShaker, gHCM and persistantLampPostPosBirdy
  (32/8/32 to 30/6/30), and gHCM 6 is below 51a740's floor of 7. Shadows.h is libGTASA's DIEs, so there's no backed +2
  there. The patch is ready (`~/.cache/gtasa-pc/fm/l61/cshadows.diff`, with Shadows.cpp:998's comment to update) for
  when gHCM is 9 or more. The stand-in is still at Main.cpp:55-57.

wid (#4144) looked for that room and found none. gHCM needs +2 to +9 ahead of it from outside Camera.cpp, and every
backed lever in Camera's headers is a removal. The Android declarations they lack are mobile's (Camera.h's `friend
CalcScreenCoors` is Android's workaround for access), and a wrap round 64 would need -55 to -62 of removals. After
#4144, gHCM is still 8 (Camera -1..+11). wid's lead: a +2 backed addition to the precompiled header now fits every
fragile unit. It moves 51b850's PCH key (CVector::CVector) with the rest, and CShadows' -2 moves only Camera's own
keys, so the pair needs its own measurement. wid's estimate was that CShadows needs +3 or more there, and +3 breaks
PedGroup's 5f8180.

**Issues:** #4061: CHeli resolved and CShadows proved count-blocked (#4143, with stdkey's RtQuatNegate and BoneNode's
DEGTORAD written out; aud61 audited it). #4061 stays open for the CShadows stand-in, its one tag left. See
[11-25-1543](2026-11-25-1543-single-bracket-pairs-that-pay-a-scheduler-count-are-plain-code-and-only-nodes-ahead-of-the-cut-in-stream-order-count.md)
and [11-25-1543 (Android's macro)](2026-11-25-1543-a-declaration-androids-own-first-draft-makes-in-the-same-file-is-at-home-there-so-date-both-sides-with-git-log-l-before-tagging-it.md).
