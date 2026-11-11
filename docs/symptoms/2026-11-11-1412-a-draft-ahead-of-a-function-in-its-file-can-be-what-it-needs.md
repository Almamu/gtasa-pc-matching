# A draft ahead of a function in its file can be what that function needs to match

Family: tools

**Symptom:** a function compares clean under `--flags /DNONMATCHING` (or `--draft`) and is far off in the matching
build, with nothing of its own under `#ifdef NONMATCHING` and no header block that matters.
`CPlane::DoPlaneGenerationAndRemoval` (6cd2f0, #279) matched with Android's locals under `/DNONMATCHING`, and in the
matching build its frame was 0x10 bytes bigger and 1587 bytes differed.

**Seen:** Planes.cpp has two drafts ahead of it, `CPlane::PreRender` (6c94a0) and `CPlane::FindPlaneCreationCoors`
(6cd090, the function right before it in the original). With each draft's `#ifdef` taken away in turn:

- `FindPlaneCreationCoors`'s body compiled, `PreRender`'s not: it matches, funclets included, with and without
  `/DNONMATCHING`.
- `PreRender`'s compiled, `FindPlaneCreationCoors`'s not: only the funclet's slot for the `new`'d vehicle differs
  (`[ebp - 0x74]` against `[ebp - 0x68]`, 2 bytes).
- Neither: the 1587 bytes.

As either body fixes most of it, it's what's defined ahead of the function rather than anything about the callee
(likely the symbol numbering the pads of #1204 and #1259 work through, **unconfirmed**).

**Try:** when a function matches only with `NONMATCHING` defined, take the `#ifdef` off the drafts ahead of it in the
file one at a time. A draft is the original's function, so compiling its body in the matching build (its asm is still
what's linked, and its row stays `nonmatching`) stands in for what the original file had. It's still a dependency on
a draft, so it gets a FAKEMATCH issue (#1668), as a pad does.
