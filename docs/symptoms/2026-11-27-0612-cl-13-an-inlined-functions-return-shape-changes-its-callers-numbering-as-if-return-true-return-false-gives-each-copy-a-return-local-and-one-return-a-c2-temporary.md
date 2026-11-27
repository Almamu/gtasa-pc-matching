# cl 13: an inlined function's return shape changes its caller's numbering, as if/return true/return false gives each copy a return local and one return a C2 temporary

Family: calls

**Symptom:** a C2 numbering site needs a few more never-freed C2 temporaries ahead of it with no change in local
symbols, and nothing in the caller's own text gives them. CRope::Update (557530, #2739) with libGTASA's `DotProduct(Diff,
WeightSpeed)` and none of #4067's locals is 11 bytes off at +8b9: rd2's c2sim replay put the window at 3 to 14 more
never-freed C2 temporaries before `SetPosition(NewWeightCoors)`, local symbols unchanged. One local symbol fewer fixes
DotPr too, but moves the ped search's `(PickUpCoors - EndOfRopeCoors).x` out of the first slot of its pool ($2080 to
$2014), 13 bytes at +110c
([11-27-0447](2026-11-27-0447-crope-updates-x-members-are-numbered-by-the-inliner-at-operator-minus-equals-and-operator-minus-and-a-c2sim-replay-shows-no-backed-form-pays-both-of-its-sites.md)).

**Try:** change how an inline that's expanded ahead of the site returns. Each inlined copy gets what its return shape
gives it: an inline written as `if (...) return true; return false;` gets a return local (a C1 local symbol) at every
copy, and one written as a single `return` of an expression gets a C2 temporary instead. Update's first copy of
`CRope::DoControlsApply`, in the controls block (main's Ropes.cpp:598), is ahead of `WeightSpeed -= RopeBaseSpeed`, and
DoControlsApply is the one inline there whose body is Ropes.cpp's own. rd3 measured each form at that copy, as (never-freed
C2 temporaries, local symbols) with pool-hooked logging cl 13 (zsrv's scratch `fm/rd3/`):

| DoControlsApply | adds | Update | out-of-line 555fb0 |
|-|-|-|-|
| if / `return true` / `return false` (main before #4226) | a return local | 11 at +8b9 | matches |
| `return (...) ? true : false;` | +1, -1 | 13 at +110c | matches |
| `return a \|\| b;` (Android's) | | 13 at +110c | 21 bytes |
| `bool b = ...; return b;` | +2, 0 | 11 at +8b9 | matches |
| `bool b = crane \|\| types; if (b) return true; return false;` | +4, +1 | differs | differs |
| `bool bCraneControlled = crane; return bCraneControlled \|\| types;` | | matches | returns in eax |
| **`bool bCraneControlled = crane; return (bCraneControlled \|\| types) ? true : false;`** | **about +4, 0** | **matches** | **matches** |
| the same with `(bool)(...)` | | matches | matches |

#4226 landed the ternary form (main's Ropes.cpp:101-112): the crane half of the test is a named local, the conditions
and their order are unchanged, the probe and #4067's four locals are gone, and DotPr is `DotProduct(Diff,
WeightSpeed)` (main's Ropes.cpp:678). `? true : false` (or a `(bool)` cast) is there because cl 13 types `||` as int:
a bare `return a || b;` from a bool function makes the out-of-line copy return `xor eax, eax` / `mov eax, 1`, where the
original has the byte forms. aud100 found no form without one of the two that matches both copies (`!= false`, two
locals, two early returns and the if form with the local all differ in one or both).

It isn't the original's text: libGTASA's DoControlsApply (libGTASA's Ropes.cpp:474) has rows at 476:8, 476:40,
476:43, 477:44, 478:40 and 479:14/38/69, which fit the if form, and its DWARF has no local (the abstract DIE has only
`this`). It's landed under the 2026-11-24 ruling, as a readable local and a redundant but plain idiom (aud100, #2739
7210954473, with the flags for the maintainer: if a redundant `?:` counts as unreadable, the alternatives are a tag or
the byte-identical cast). #2739 is closed.

Before trying this on another numbering tag, list the inlines expanded ahead of the site whose bodies are the unit's
own (a header inline's body is shared with every unit, and libGTASA's DWARF inline tree checks it): their return
shape is the lever, and the replay says how many temporaries the site needs.
