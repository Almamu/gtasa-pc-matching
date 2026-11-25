# An expression written twice that C2 merges still takes late-temporary numbers and leaves no code

Family: locals

**Symptom:** a tag keeps a dead class-V block (`bool bDebug = false; if (bDebug) { ... }`) only for the late
temporaries' (`tvN`) numbers, and the docs say no live code can add value-numbered nodes without adding instructions.
cfa's [11-25-1407](2026-11-25-1407-a-code-less-tests-spelling-class-decides-which-c2-passes-it-reaches-a-literal-a-known-variable-or-a-threaded-repeat.md)
says it for #2740 ("a bracket or a named float gives about 1 each"), and the late-temporary table
([11-25-1407](2026-11-25-1407-a-late-temporarys-number-is-32-times-the-pools-opened-before-the-late-pass-plus-the-late-temporaries-before-it-so-a-dead-block-in-a-big-function-moves-only-pools.md))
lists only brackets and named locals as live constructs.

**Try:** there is one more live lever. An expression the text writes again, which C2 merges as a common subexpression,
is value-numbered like any other and leaves no instruction. esc (#4136, 2026-11-25; scratch
`~/.cache/gtasa-pc/fm/esc/s3.cpp`, logging cl 13, `tvs.py`) logged the `tv` numbers of the same two statements S1 and
S2:

| Variant | `tv`s of S1/S2 | Change |
|---|---|---|
| base | 128 129 142 | |
| a dead class-V block of 8 byte reads ahead | 233 234 247 | +105 |
| S1's 3-product sum written again after S1, merged, live | 160 161 167 174 | +32 |
| the sum in a named local, used twice | 128 129 142 | 0: a named local takes no `tv` |
| a 4-byte sum computed twice into two used locals | 210 213 214 227 | +82 (against +53 for the sum once) |
| an unused local summing 8 bytes (a pad) | 192 193 206 | +64 |

The repeat after S1 moved S1's own numbers, so the `tv` count is global to the function, and the step is a whole pool
(32), as `tvN = 32 * P + L` predicts. So cfa's "no readable code adds code-less value-numbered nodes" has an exception,
and the readability of a repeated expression has to be judged per site. A repeat a person would write (the same
member chain read twice, a sum the text needs in two places) is plain; twenty repeats for a count are a pad by aud44's
rule.

Where it doesn't reach (measured on the open tags):

- **#2740** (UpdateVirtualChannels) needs 721 or 722 more late temporaries, about 22 pools; no natural repeat is
  that big. Still blocked.
- **#2730** (UpdateCarOnRails) needs two pools fewer, or about +960 (30 pools), and a repeat only adds pools. Its
  natural repeats (the wobble sums, the ten FindLinkPointer expansions, which are never merged) are already in the
  text (lds, #4139). Still blocked.
- **#2781** (PlayBackThisFrameInterpolation): the repeat can stand in for the probe's two pools of class-V terms but
  not for its dead GetSlot
  ([11-25-1543](2026-11-25-1543-replays-case-5-probe-is-two-probes-a-dead-getslot-numbered-in-any-class-and-two-pools-of-class-v-terms.md)).

**Issues:** none resolved; #2740, #2730 and #2781 stay blocked with this lever measured.
