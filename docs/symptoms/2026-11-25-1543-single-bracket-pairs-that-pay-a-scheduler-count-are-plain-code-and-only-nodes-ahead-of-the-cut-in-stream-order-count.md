# Single bracket pairs that pay a scheduler count are plain code, and only nodes ahead of the cut in stream order count

Family: floats

**Symptom:** a scheduler count was paid by spreading a pile of nested brackets over single pairs
([11-25-1302](2026-11-25-1302-a-scheduler-region-count-is-paid-by-single-bracket-pairs-anywhere-ahead-of-the-cut.md)),
and the function's comment says the count is the mechanism. Is that still a pad, and does "anywhere ahead of the cut"
hold? CAEVehicleAudioEntity::ProcessAIHeli (4fee20, AEVehicleAudioEntity.cpp:5528-5540), where sch's #4127 turned
#2302's seven nested pairs into six single ones and closed it.

**Try:** judge each pair, not the count. aud59 (2026-11-25, no PR; logging cl 13 compiles in
`~/.cache/gtasa-pc/fm/aud59/`) found them plain code:

- Four are the file's own style. `(20.0f * AudioLog10(x)) + c` on the front, rear and near volumes and
  `((fAngle * 0.2f) + 1.0f)` bracket a product ahead of an add, as 13 other lines of the file do (43 don't).
- Two bracket a whole right-hand side (`fAngle`, `xy_normalised`). The file has no other, but roadblocks.cpp's four
  RandomRot pairs are the same kind and were accepted as readable (#4035). libGTASA's columns at its line 7518 put
  `xy_normalised = (xy + 1.0f) * 0.5f;` with no outer pair, which the readable rule allows.
- What made #2302's form unreadable was seven pairs nested on one subexpression. One ordinary pair each, which a reader
  follows without the comment, is the bracket the 2026-11-24 ruling names as readable, and the maintainer has accepted
  single scheduler-only pairs before (#4046's Apache arm, #4035). aud44's honesty limit is for many used-once locals
  the DWARF lacks, not for brackets. A comment that says the count is the mechanism is documentation, not disguise.

The region model holds, re-measured on its own (aud59's compiles, sch's parser read-only):

| Variant | Regions 9 + 10 nodes | `#615`s | Code against main |
|---|---|---|---|
| libGTASA's one pair | 81 + 3 = 84 | 8 | differs (`mov eax, [edi+16]` hoisted) |
| before #4127, seven nested pairs | 81 + 9 = 90 | 14 | identical |
| main, six single pairs | 81 + 9 = 90 | 14 | identical |

Each new pair is one `#615`, and region 10 is the same nine nodes before and after. Seven pairs, or six placed
elsewhere ahead of the cut, give the same code. Five differ, and five plus a pair round the frequency's whole right-hand
side (90 nodes again) differ too: that pair's node falls behind the cut. So the rule is 6 or 7 nodes ahead of the cut
in the scheduler's stream order. A node on or after the statement the cut falls in counts for nothing, however many
nodes the function has in total.

A lead with the same bytes, not landed: move xy_normalised's outer pair to `FrontLinearVolume = ((1.0f -
xy_normalised) * fSpinNormVol);` (0 instruction differences). libGTASA's columns at its line 7532 are exactly ours plus
one, which is a leading bracket there.

The same count pays a bracket variant of a home macro. l61 (2026-11-25, PR to come) wrote BoneNode.cpp's tagged
DEGTORAD copy out in EulerToQuat (6171f0) as `(euler->x * PI) / 180.0f`: the `(x * PI)` pair stops cl folding
`PI * (1/180) * 0.5` (218 to 220 bytes off without it), and the rest of the macro's nested pairs is a node count. Single
brackets on the quaternion terms' products (8 pairs) match, the same plus the magnitude's 4 too; the magnitude's 4
alone are 19 bytes off, whole right-hand sides of the quaternion stores 22 (a whole-RHS pair on a store counts 0).

**Issues:** #2302 stays closed (audited). No tag restored. #4061's BoneNode DEGTORAD copy written out (l61).
