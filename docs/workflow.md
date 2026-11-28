# Workflow

The decompilation is split into chunks, one GitHub issue each, for people and agents alike.
[decompiling.md](decompiling.md) has how to make a function match, and
[contributing-with-agents.md](contributing-with-agents.md) the short path for working with an agent.

## Chunks

`tools/issues.py` builds the issues from `config/functions.csv`. Each is labelled `decomp-chunk`, plus `game` or
`renderware`, and covers one source file, or part of one when a file is too big for an issue. The body lists the functions
with their address and size. There are 384, and libraries have none, as they aren't decompiled.

```sh
python3 tools/issues.py build/issues            # writes each issue's title and body, to check them first
python3 tools/issues.py build/issues --create   # opens the ones GitHub doesn't have yet
python3 tools/issues.py build/issues --update   # rewrites the ones it has, which loses any ticked boxes
```

## Taking a chunk

1. **Claim it** with a comment on its issue, so that nobody else starts it ([Claims](#claims)).
2. **Branch** from `main` (`chunk-<issue>-<short-name>`).
3. **Decompile** its functions into `src/<unit>`, the unit from the issue's title (step by step in
   [decompiling.md](decompiling.md); agents can use the `match-chunk` skill).
4. **Check** it ([Before a pull request](#before-a-pull-request)).
5. **Open a pull request** that references the issue, `Closes #N` once every function of the chunk matches and `Refs #N`
   otherwise. Start the title with the issue number (`#142: CEntity's position functions`), so that the list shows which
   issue each change belongs to. Draft pull requests are welcome for work in progress.
6. **Landing it is the maintainer's job**, conflicts included. Open pull requests are squash-merged into `main`
   ([Landing pull requests](#landing-pull-requests)), so stop at the open pull request, and open it as a draft if it isn't finished. Once it's
   open you're done: don't keep it up to date with `main` or watch it. It's closed when its commit lands, which shows its
   number, and the maintainer only comments if they need something only you can answer. Nothing runs on a pull request, so
   [the checks](#before-a-pull-request) you ran are what it's trusted on.

   A branch stacked on a squashed one has to be rebased onto `main`, as it still carries commits that are already there.

## Claims

- **A claim** is a comment on the issue ("Taking the whole chunk.", or the functions you're taking, with the branch if
  there is one). Nobody else starts those functions meanwhile. Claim one chunk at a time per person or agent.
- **It stays valid while there's activity**: a pull request (a draft counts), a push to its branch or a comment on the
  issue. If it takes longer than 6 hours, an agent has to comment on the issue from time to time, saying where it is, before
  the 6 hours are up each time.
- **After 6 hours with no activity the claim has expired**, and anyone may take the chunk with a comment saying so. Work
  already pushed is the new claimer's starting point.
- **Releasing a claim**: when you stop with work left, say on the issue what's done, what's left and what you'd try next.
  A released chunk is free at once. Don't hold a claim you aren't working on, and don't leave work unpushed: a function
  that works but doesn't match is a draft, which goes in through a pull request where the next person can pick it up.
- **Partly done chunks** stay open, having said `Refs #N`. To continue one, claim it again and start from the comments on
  the drafts in `src/`, which say what differs.
- **Cleanup issues** (label `cleanup`) are claimed the same way.

## Done

- A function is done once `tools/try-func.py --accept` takes it, and `tools/build.py` still ends in `matches`.
- **Work in progress is a draft**: it stays in `src/`, in `#ifdef NONMATCHING` with a comment saying what differs. There's no
  separate folder for drafts. The asm stays too, and only `--nonmatching` builds link it ([decompiling.md](decompiling.md#non-matching-builds)).
- **Bytes the crack rewrote don't stop a function**: if what differs is only the forms the crack reassembled some functions in,
  `try-func.py --equivalent` records it as equivalent, and the asm stays what's linked ([decompiling.md](decompiling.md#equivalent-functions)).
  If VC10 also gives the Steam exe's bytes for it, `--dual` records it as dual, which counts as done ([decompiling.md](decompiling.md#dual-matches)),
  and the build then links it from `src/` by way of a patch ([decompiling.md](decompiling.md#patching-dual-functions-in)).
- **Workarounds are marked**: code that matches but probably isn't what the original said gets a `// FAKEMATCH (#N): <why>`
  comment and an issue labelled `cleanup` to find the natural form ([decompiling.md](decompiling.md#workarounds)). They're
  fine to merge: the function counts as matching, and the issue keeps the debt visible. Anyone may open a `cleanup` issue
  without asking.
- **What was learned is written down**: anything new in a file of [symptoms/](symptoms/README.md), and an entry in
  [journal/](journal/README.md).

## Before a pull request

```sh
python3 tools/build.py                 # LINK 7.0's link: must end in "matches"
python3 tools/try-func.py --all        # everything accepted still compares clean
python3 tools/build.py --nonmatching   # the drafts link (LINK 7.0's link)
python3 tools/build.py --nonmatching --ld --link-only   # the same with GNU ld, which the next compares with
python3 tools/link7.py --nonmatching --check   # LINK 7.0 links the same objects to the same code and data
python3 tools/check-relocation.py      # if you added drafts: the game still moves
python3 tools/report.py --summary
python3 tools/gen-ide.py --check       # if you added, removed or renamed a file of src/: run it without --check
python3 tools/check-build-tools.py     # if you changed tools/
```

What each says:

- `build.py` makes two exes. `build/gta_sa_original.exe` has every dual and equivalent function from `src/`
  through the SecuROM pass and has to be the compact exe (`config/gta_sa.sha256`); `build/gta_sa.exe` has the dual
  functions `config/dual-patch.csv` has bytes for compiled from `src/`, the equivalent ones through the pass, and has to
  be the compact exe with that patch applied (`config/gta_sa_patched.sha256`). Both place the same functions from
  `src/`, so VS.NET 2002's LINK 7.0 links them once (`build/link7/gta_sa.exe`, from the script build.py writes; `--ld`
  links with GNU ld instead, `build/obj/gta_sa.exe`) and `tools/postlink.py`'s passes make the two of it, which
  differ only in what the SecuROM pass rewrites; a second link is made only if they ever place different ones. It only
  ends in `matches` if both are, and fails before linking if the patch is out of date with `config/matched/`
  ([patching dual functions in](decompiling.md#patching-dual-functions-in)). `build.py --original` links only the
  first, and leaves it in `build/gta_sa.exe` as well, so its sha256 is the compact exe's.
- `try-func.py --all` compares every recorded function against `build/gta_sa_original.exe`: matching ones byte for
  byte, equivalent and dual ones instruction by instruction where SecuROM rewrote them, and dual ones' VC10 side
  against the Steam exe where it and `deps/vc10` are.
- `build.py --nonmatching` links everything in `src/`, drafts included, wherever it lands, with LINK
  (`build/link7/gta_sa_nonmatching.exe`); there's nothing to compare. It takes its object order from the matching
  build's map, so `build.py` comes first.
- `build.py --nonmatching --ld --link-only` links the same with GNU ld (`build/gta_sa_nonmatching.exe`), and
  `link7.py --nonmatching --check` links the same objects with LINK again and compares the two: each input section has
  to have ld's bytes in LINK's exe but for pointers that moved with what they point to. It exits 1 on anything else in
  the game's, RenderWare's or asm/'s objects ([linking with LINK 7.0](decompiling.md#linking-with-link-70)). Run them
  in this order, on the same tree: the check reads whatever ld's exe is there.
- `gen-ide.py --check` says whether the IDE projects in `ide/` list `src/`'s files as they are now
  ([ide/README.md](../ide/README.md)). A file missing from them can't be browsed in the IDE, and VS.NET 2002's
  NonMatching link (`ide/vs2002/`, which compiles them) stops at it; tools/build.py doesn't read them.
- `check-build-tools.py` says whether every file of `tools/` is in one group of [tools/README.md](../tools/README.md),
  and whether the build's tools (its first group) still import and run only each other.

If you recorded a dual function, `try-func.py --dual` will have made the patch again (`tools/make-patch.py`, which needs
the compact exe): commit `config/dual-patch.csv` and `config/gta_sa_patched.sha256` with it. Two pull requests that
each add one conflict in the sha256: run `make-patch.py` on the merge.

Two pull requests can each pass and still break `main` together, so check `main` after a burst of merges.

## Landing pull requests

The maintainer squash-merges each pull request, one commit per pull request with its title and number, after squashing it onto
the current `main` locally and running [the checks](#before-a-pull-request) on the result. Several can be checked together:
stacked one after another on `main`, checked once at the tip, then merged in order, each merge checked to leave `main` equal to the
tree that was checked.

- **Conflicts are the maintainer's.** They're resolved on the pull request's branch, as a merge commit with `main` whose tree is
  the one that was checked, so the merge brings exactly that. A branch stacked on one that has already landed is applied from its
  own commits only.
- **What's checked by hand:** pull requests that change more than `src/`, `asm/`, `docs/` and `config/{matched,aliases,labels}/`,
  and any that remove or change existing alias rows, equivalents outside `config/rewritten.csv`, and FAKEMATCHes without a
  `cleanup` issue.
- **Pads tuned by the maintainer:** some functions only keep their registers with a pad of declarations ahead of them (PedGroup.cpp's
  #1602, Camera.cpp's #2103, #2205 and #2482), and a header change elsewhere can flip them. A pull request that does is still welcome: say so in its
  body, and the pad is re-tuned when it lands.

Nothing runs on a pull request, so the checks you ran are what it's trusted on until then. `report` runs on `main` after each
merge.

## Pipelines

`.github/workflows/report.yml` runs on every push to `main`, on the self-hosted runners: it builds the game, checks that
it's byte-identical to both targets (the compact exe from asm, and the patched exe with the dual functions from `src/`),
runs `try-func.py --all`, links the non-matching build and uploads the progress report. The site's fuzzy figure counts a
draft by how much of its code is the original's, compared instruction by instruction with addresses left out, so a draft
a few bytes off counts nearly in full and one far off counts little. A build that
stops matching reports nothing, and decompilati.onl only imports successful runs on `main`. If pipelines stop working,
`tools/post-report.py` sends the report from a maintainer's computer.

`.github/workflows/verify.yml` is switched off, as the maintainer's local checks replaced it (`gh workflow enable verify.yml` brings it back). It ran
the same checks on each pull request, one at a time, with a queue that outlasted the work and let conflicts come back while waiting.

Three builds run at a time across all the runners, which share 8 GB (`tools/ci-slot.sh`), so a run can sit in `Build and compare`
for a while with nothing wrong. `report` has a slot of its own besides, and `actions-runner-5` to itself through the `report` label, as the others have `verify`: on
a shared runner each merge would replace it at the back of the queue, and it might never start. They keep assembled objects by content in `/tmp/gtasa-obj-cache` on the runners, so a run only
assembles what's new. Objects only go in after a build has matched, and `GTASA_OBJ_CACHE` turns it on anywhere else. What `cl` compiles is kept the same
way, in `compiled/` under that cache or in `build/compiled` without one, and a file only recompiles when it, a header it reaches
or a file its extra flags force in (`/FI`) changes. Only `build.py` compiles into `build/src`: every other tool compiles into a
folder of its process's own under `build/tmp`, so runs at once can't cache each other's objects, and `tools/verify-cache.py`
compares what the cache holds for the tree with fresh compiles. The cache
can be deleted at any time, and is only ever slower without it.

The toolchain can't be in the repository, so the zip from `tools/package-deps.py` is downloaded with
three secrets (`TOOLS_URL`, `TOOLS_USER`, `TOOLS_PASSWORD`) and kept only for the run. `verify.yml` needs them too, so it
fetches the toolchain before anything of the pull request is on the runner, and the secrets are only ever in that step. The
compiler then reads the pull request's files, but nothing of it runs.

## Written records

| Where | What |
|---|---|
| [decompiling.md](decompiling.md) | What's true now: the process, and the symptom tables |
| [symptoms/](symptoms/README.md) | New findings, one dated file each, folded into the tables from time to time |
| [journal/](journal/README.md) | What was done and decided, one dated file per entry. It's history, and doesn't get rewritten |

Mark anything not yet verified as **unconfirmed**, and say how it could be verified.
