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
6. **Merging is the maintainer's job**, and `verify` only checks: once it has passed, the maintainer or their agent squashes the
   pull request into `main`, the only merge the repository allows. So stop at the open pull request, and open it as a draft if
   it isn't finished. `verify` runs `main`'s tools and workflows whatever a pull request does to them, so anything that changes
   more than `src/`, `asm/`, `docs/` and `config/{matched,aliases,labels}/` needs reviewing and testing by hand as well
   ([Pipelines](#pipelines)).

   Getting a pull request in is the maintainer's job too, conflicts included. Once it's open and `verify` has passed, you're
   done: don't keep it up to date with `main` or watch it, as the maintainer merges `main` into the branch, with new commits,
   whenever it's needed. They'll only comment if they need something only you can answer. If `verify` fails on your own changes
   while you're still on it, fix that with new commits.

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
- **Workarounds are marked**: code that matches but probably isn't what the original said gets a `// FAKEMATCH (#N): <why>`
  comment and an issue labelled `cleanup` to find the natural form ([decompiling.md](decompiling.md#workarounds)). They're
  fine to merge: the function counts as matching, and the issue keeps the debt visible. Anyone may open a `cleanup` issue
  without asking.
- **What was learned is written down**: anything new in a file of [symptoms/](symptoms/README.md), and an entry in
  [journal/](journal/README.md).

## Before a pull request

```sh
python3 tools/build.py                 # must end in "matches"
python3 tools/try-func.py --all        # everything accepted still compares clean
python3 tools/build.py --nonmatching   # the drafts link
python3 tools/check-relocation.py      # if you added drafts: the game still moves
python3 tools/report.py --summary
```

The `verify` pipeline runs the first three on every pull request, but it takes minutes and these are quicker to act on.
Two pull requests can each pass and still break `main` together, so check `main` after a burst of merges.

## Pipelines

`.github/workflows/report.yml` runs on every push to `main`, on the self-hosted runners: it builds the game, checks that
it's byte-identical, runs `try-func.py --all`, links the non-matching build and uploads the progress report. A build that
stops matching reports nothing, and decompilati.onl only imports successful runs on `main`. If pipelines stop working,
`tools/post-report.py` sends the report from a maintainer's computer.

`.github/workflows/verify.yml` runs on every pull request and does the same checks. It runs main's tools on the pull request's `src/`, `asm/` and `config/{matched,aliases,labels}/`, which
`tools/ci-pr-files.py` takes as data, so anything else a pull request changes isn't what's being checked: changes to `tools/`
or the workflows only take effect once merged, and need the maintainer's eye. Runs test the pull request merged into `main`, as that's what would land, so a branch that's behind doesn't need updating unless it
conflicts. `report` on `main` is what catches two that only break together, as they're each tested without the other.
A run that fails at checkout with a `404` means the pull request conflicts with `main`, as there's no merge to test, and the maintainer merges `main` into it.

Three builds run at a time across all the runners, which share 8 GB (`tools/ci-slot.sh`), so a run can sit in `Build and compare`
for a while with nothing wrong. `report` has a slot of its own besides, and `actions-runner-5` to itself through the `report` label, as the others have `verify`: on
a shared runner each merge would replace it at the back of the queue, and it might never start. They keep assembled objects by content in `/tmp/gtasa-obj-cache` on the runners, so a run only
assembles what's new. Objects only go in after a build has matched, and `GTASA_OBJ_CACHE` turns it on anywhere else. What `cl` compiles is kept the same
way, in `compiled/` under that cache or in `build/compiled` without one, and a file only recompiles when it or a header it reaches
changes. The cache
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
