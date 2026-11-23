# Declare locals in the order and place libGTASA's decl lines and scopes show, not in the DIE order of a one-line declaration

Family: locals

**Symptom:** our function declares its locals in another order from libGTASA's DWARF `decl_line`s, or at another
place: in a block where the DIE is at function level, or at the top where the DIE's line is further down. The rows
on those lines are off by a `float ` or a `bool `. Or a DIE sequence seems to say which of `float a, b;` came first.

**Try:** take the order and position from the `decl_line`s mapped back through a fresh line-diff table, and from the
DIEs' lexical blocks. Check each one with an r15c splice of the whole function (dpos, #3925;
`~/.cache/gtasa-pc/fm/dpos/kit/dscan.py` and `spl.sh`). dpos moved locals in 14 functions in 12 files. cl 13 gave the
same bytes for every move: plain locals' order and position, with no statics and no constructors, reached neither its
frame nor its registers in any of them.

- `CVisibilityPlugins::RenderHeliRotorAlphaCB` (7340b0) has DIEs pClump 1109, pCarFrame 1110, `result` 1111,
  `dotProduct` 1112, pFrame 1113. So `RwV3d result; float dotProduct;` go between pCarFrame and pFrame
  (VisibilityPlugins.cpp:623-624), and `dotProduct = ...` is assigned later. Row 1119's column 16 was 15 with a
  `float ` in front of it. Its DIEs are listed pFrame first, which is not their line order, so the DIE order alone
  says little. The tail rotor's callback (734170) is the same at 1137/1138, row 1145.
- `CQuaternion::Slerp` (59c300) has `fAlpha` and `fBeta` both on line 258 at function level (Quaternion.cpp:63),
  before the `if (fTheta == 0.0f)` on 260.
- `CCurves::CalcSpeedVariationInBend` (43c660): `float DotProduct = StartDirX * EndDirX + ...;` sits at 247, two
  lines below ReturnVal, because row 247's first column, :31, is where that text puts the `*`
  (conversations.cpp:1042).
- `CEventGlobalGroup::GetSoundLevel` (4ab900) has `fEventNoise` (ren's lead for our `fLevel`) at function level
  (464), between fNoiseTotal and the `for`.
- The others are `PruneReferences`, `DeleteCP`, `TestRoomForDummyObject`, `RenderEntity`'s `bResetColours`,
  `AddReplacementUpgrade`, and four plain reorders. dpos's table is in `~/.cache/gtasa-pc/fm/dpos-result.txt`.

**One declaration's DIE order doesn't choose the declarator order.** libGTASA lists Slerp's `fAlpha` DIE ahead of
`fBeta`'s. r15c lists whichever local holds the end weight first: `fAlpha, fBeta` and `fBeta, fAlpha` give the same
DIE order, and so does Android's in-block `fStartWeight, fEndWeight`. So the order can't pick a declarator order,
and only the lines and the scopes count for that. It does follow the roles, though. dpos ran its splices with ren's
names (#3920), which were the wrong way round, so they listed `fBeta` first and seemed to reproduce nothing.
libGTASA's location lists have `fAlpha` in d0, the value that multiplies quatEnd, and `fBeta` in d1, the value that
multiplies quatStart. With those names, every r15c splice lists `fAlpha` first, as libGTASA does (aud32). Several locals on one
`decl_line` with no row there were one declaration
([11-20-0710](2026-11-20-0710-an-inlined-calls-call-line-places-an-assignment-and-locals-on-one-declaration-line-are-one-declaration.md)).

**Where the initialisers go, the code size can settle.** `CFormation::FindNearestAvailableDestination` (548b54 in
libGTASA, 184 bytes) has `Int32 NearestDest, Dest` on 635 and `float NearestDistance, Distance` on 636, two
declarations of two. With the initialisers inside those declarations, r15c gives 180 bytes. Android's text, which
ours has (formation.cpp:313-316: NearestDistance initialised first, four declarations), gives 184. So the size rules
the first spelling out, but no spelling that fits both the lines and the size was found, and it stays a lead. dpos's 62
other order candidates are in `~/.cache/gtasa-pc/fm/dpos/leads.txt`. A function-local static's order moves data
placement, so it's out of this rule's reach.
