# A DWARF local with a constant that our text lacks entirely is byte-neutral almost always, so sort a scan's hits by Android's use count

Family: locals

**Symptom:** libGTASA's DWARF has a local with a `DW_AT_const_value` or a location list that starts with a constant,
and our function has no local of that name at all. Earlier scans missed them: they compared r15c splices (which
compile Android's text, where most of these are declared) or looked only at no-location variables. Android had
declared most of them, often with an "unused" note, and PC's text had never taken them.

**Try:** scan by name and declaration line over every mapped function, then declare the constant ones first. nol6
(#3814; `~/.cache/gtasa-pc/fm/nol6/kit/scan.py`, mangled-name DWARF, no splice) compared 12,778 functions and
counted a name declared at N distinct DWARF lines as needing N declarations in ours. It found 1,477 items in 704
functions (`fm/nol6/scan-all-items.tsv`): 963 missing, 340 possibly renamed (ours has a local the DWARF lacks), 108
already noted in a comment, 56 statics and 10 count differences; by kind 758 located, 471 with no location, 227
constant and 21 addresses. nol6 declared 59 unused constant locals in 36 files at their DWARF line and scope, each
initialised to its constant
([11-21-1657](2026-11-21-1657-an-unused-locals-constant-dwarf-location-is-its-initialiser-when-nothing-else-assigns-it.md)),
and 59 of 60 tries kept the bytes under cl 13 (`TimeForFlash = 1500` at Frontend_PC.cpp:854 and :1443,
`bDrawFXAsStrips = true` at PostEffects.cpp:1397, `bSimultaneousFire = true` at Vehicle.cpp:3575, ...). The one that
didn't: CWeaponEffects::Render's `float m_fSpread = 1.0f` (DWARF 385) at its else block's start is 10 bytes off from
+a10, so a declared local can still renumber cl's symbols in a big function. nol6 left a plain note there, which
rct (#3820) made a FAKEMATCH (#3818) tag: PC's bytes don't exclude the local, so it isn't RV (WeaponEffects.cpp:214).

Sort the rest by how often Android's text uses the name before trying any. One that Android uses more than once
usually means mobile code PC lacks, or a use PC folded away, and needs evidence per site from the rows (nol6 left 86
such constant items). Leave out names Android uses only in mobile features, bodies PC rewrote, and the count-fragile
units' items until they're priced (24 constant items in Camera.cpp and the other fragile units). The 509 located and
291 no-location missing items are the next leads: 370 have an Android declaration used at most three times, which
is what streaming's named copies looked like
([11-22-1543](2026-11-22-1543-a-located-dwarf-local-holding-a-call-result-our-text-indexes-with-directly-is-a-named-copy-pc-folded.md)).
Take those file by file with the rows.
