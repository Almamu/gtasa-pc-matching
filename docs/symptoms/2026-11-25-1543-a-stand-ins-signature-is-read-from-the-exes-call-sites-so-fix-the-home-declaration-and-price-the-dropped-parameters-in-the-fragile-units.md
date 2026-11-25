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

Then put that signature in the home header, include it, and drop the stand-in. The definition's decorated name changes,
so config/matched's name column has to follow (the one edit the tools don't make, as in #3248). The caller's alias row
usually has the new name already, since try-func wrote it for the stand-in. Price the header change with il-dump on
Camera.cpp first: a removed parameter is -1 per declaration in every reader, and static against member is 0.

- **CHeli::SpecialHeliPreRender** (6c4750): its only call (5539fc) sets no `ecx` and the body is a bare `ret`, so it
  is static. Heli.h made static, Renderer.cpp includes Heli.h, matched name `QAEXXZ` to `SAXXZ`: 0 on Camera's keys.
- **CShadows** (Main.cpp): the calls at 53dde4, 53ddf2, 53e0c3 and 53e0c8 push nothing and the bodies don't read the
  bool Android passes (`true`/`false`), so PC's has no parameter. Fixing Shadows.h and Shadows.cpp gives 0 failed
  everywhere but Camera 51a740: the dropped parameter is -2 on gHandShaker, gHCM and persistantLampPostPosBirdy
  (32/8/32 to 30/6/30), and gHCM 6 is below 51a740's floor of 7. Shadows.h is libGTASA's DIEs, so there's no backed +2
  there. The patch is ready (`~/.cache/gtasa-pc/fm/l61/cshadows.diff`) for when gHCM is 9 or more.

**Issues:** #4061: CHeli resolved and CShadows proved count-blocked (l61's PR, with stdkey's RtQuatNegate and
BoneNode's DEGTORAD written out; see
[11-25-1543](2026-11-25-1543-single-bracket-pairs-that-pay-a-scheduler-count-are-plain-code-and-only-nodes-ahead-of-the-cut-in-stream-order-count.md)
and [11-25-1543 (Android's macro)](2026-11-25-1543-a-declaration-androids-own-first-draft-makes-in-the-same-file-is-at-home-there-so-date-both-sides-with-git-log-l-before-tagging-it.md)).
