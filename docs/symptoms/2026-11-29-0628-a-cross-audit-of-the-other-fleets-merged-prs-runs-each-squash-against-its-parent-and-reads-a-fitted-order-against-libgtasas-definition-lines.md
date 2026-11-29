# A cross-audit of the other fleet's merged PRs runs each squash against its parent and reads a fitted order against libGTASA's definition lines

Family: tools

**Symptom:** a merged PR from another fleet says "same bytes, every gate green", and a fitted order or include line in
it reads as backed. Nothing re-checks it, and its numbers become the next PR's base.

**Try:** aud139's method (#3751
[7250604342](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7250604342); zsrv's scratch
`fm/aud139`, kit `run.sh`/`chain.sh`), on the maintainer fleet's #4350, #4352 and #4353:

- **A chain of full runs**, one worktree, serially, each tree detached at its squash commit and compared with its
  parent's run: build.py `matches` twice, `try-func.py --all`, `--nonmatching`, check-relocation, data-coverage,
  bssdump, strict, crX `cwprobe --full`, `link7.py --compare`, cen6's copies, the LINK 7 image, pairreg, a map grep
  and objcmp. About 25-42 minutes a tree.
- **The evidence by hand:** every address in the PR's comments by objdump of the original; each moved definition's
  line in libGTASA's DIEs (theirs, armv7 and arm64); and Android's text with `git log -S`, to tell an Android line from
  a PC form added later.

**What it found.** All three are sound: the gates are green and the figures are the PRs' own (copies
230 → 222 → 220 → 217, image 88,842 → 87,781 → 87,701 → 85,320). Two points, posted:

- **#4350's Placeable.cpp** (src/Game/Core/Placeable.cpp:331-352) puts FreeStaticMatrix and the destructor ahead of
  AllocateStaticMatrix. libGTASA (theirs) and Android have AllocateStaticMatrix :513, AllocateMatrix :546,
  FreeStaticMatrix :578, RemoveMatrix :590 and `~CPlaceable` :394. So the fitted order reverses a DWARF order, and the
  comment doesn't say so, where #4324 had kept libGTASA's order among moved functions. aud139 suggested a comment
  naming :578, or a ruling on whether such an order needs a tag. Not answered yet.
- **#4352's Quaternion.h include** also moves two pairs it doesn't list (entryexits' CVector2D() and
  EnableControlsPedCode, AnimManager's GetLinkPtr and GetFirstAssocGroup), both toward the original's order.
- Not posted: script.cpp's "(Android has it at its script.cpp:30)" is PC's old place, between General.h and Pad.h, so
  Android doesn't back that move. The line is copies-only, which is fine, but the parenthesis can read as backing.

So for a fitted order, check it against libGTASA's definition lines as well as the original's addresses: a form can
be right for the layout and still reverse the DWARF without saying so.
