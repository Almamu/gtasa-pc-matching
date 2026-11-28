# 2026-11-28: #3736 (lsw) the LINK 7.0 switch, prepared as a draft pull request

The user's decision (2026-11-27/28): the final build is the sources and the original's tools only, LINK 7.0 linking
cl 13's, VC6's and ML 7's objects and the original libraries, with no order emulation. `LINK7_BY_DEFAULT` goes True
only once `link7.py --matching` matches as it is. This entry is the pull request that makes the switch, opened as a
draft now so that the flip is one merge later (f21's checklist, docs/journal/2026-11-27-1000-f21-*; sw's plan,
ROADMAP.md Phase 2).

## Done

- tools/build.py: `LINK7_BY_DEFAULT = True`, and its docstring says LINK is the default with nothing emulated.
- `tools/gen-ide.py` run: ide/vs2002's MatchingLink7 is its Matching, and build.py's Matching went from the solution.
  The NMake projects don't change (ide.py reads the constant).
- report.yml: the two `continue-on-error` LINK steps went; its `build.py` and `build.py --nonmatching --link-only`
  are LINK's. The non-matching step in report.yml and verify.yml runs in a ci-slot.sh slot now, as LINK's
  non-matching link had (it compiles src/ and runs LINK under wine).
- The `link7.py --nonmatching --check` gate compares with ld's build/gta_sa_nonmatching.exe, which the default
  `build.py --nonmatching` no longer writes: the checks now run `build.py --nonmatching --ld --link-only` before it
  (CONTRIBUTING.md, docs/workflow.md, the match-chunk skill), and its refusal says so. binutils and `--ld` stay, for
  that, check-relocation.py's moved link and securom.py's and make-patch.py's trial links.
- Docs naming the default: README.md, CONTRIBUTING.md, docs/workflow.md, docs/decompiling.md, ROADMAP.md Phase 2 and 3,
  ide/README.md, tools/README.md.

## Decided

- asm/rdata/00858380, 00884c39, 0088df44 and asm/data/008a5a4c (docs/data-left.md: bytes LINK writes itself) stay at
  the flip. LINK's link leaves them out already; ld's matching link, which check-relocation.py, securom.py and
  make-patch.py still make, needs them. They can go when ld's matching link does.
- Kept the check gate (run after ld's non-matching link) rather than dropping it: it's the only check that LINK and ld
  give the same code and data for the drafts.

## Measured

On main 05fc11ddc with this change, after `build.py --ld` matched:

| step | result |
|-|-|
| `build.py --link-only` (LINK, the new default) | exit 1, `doesn't match`: build/gta_sa_original.exe 216,980 bytes differ (sha 9ec1a803...), build/gta_sa.exe 214,937 (sha 37d18525...), both first at 403de0 (Building.obj's copies); the SecuROM pass refuses 40 of 204 in the compact exe and 8 of 10 in the patched one, as their bytes call moved code; 1m53s |
| `build.py --nonmatching --link-only` (LINK) | `built build/link7/gta_sa_nonmatching.exe`, exit 0, 20s |
| `build.py --nonmatching --ld --link-only` | `built build/gta_sa_nonmatching.exe`, exit 0 |
| `link7.py --nonmatching --check` after it | exit 0: 72 bytes differ with no pointer, all in LIBCMT members LINK pulls itself, 0 in the game's, RenderWare's and asm/'s objects |
| `build.py --ld --link-only` | `matches` |
| `try-func.py --all`, `check-relocation.py` (ld's build) | 0 failed; 0 bytes differ with no pointer |
| `gen-ide.py --check`, `check-build-tools.py` | 0; 17 build tools of 65, 0 problems |

## Next

The acceptance test for merging: `build.py` (LINK) ends in `matches` for both exes with every gate green. Until the
sources give the original's order (#3750, #3751), it doesn't.
