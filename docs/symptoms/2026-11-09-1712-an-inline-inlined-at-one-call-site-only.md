# An inline inlined at one call site and not another

Family: calls

**Symptom:** two near-identical functions use the same header inline, and the original inlines it in one and calls its
out-of-line copy in the other. `CTrailer::NoSupportRequired` (`m_fSupportExtension == -1000.0f`, out of line at `6d0af0`)
is called from `CVehicle::UpdateTrailerLink` (`6dfc50`) and inlined (`cmp dword ptr [eax + 0x9ec], 0xc47a0000`) in
`CVehicle::UpdateTractorLink` (`6e0050`); this cl calls it in both.

**Try:** nothing found yet. The logging compiler scores the tractor's call at `early=18 weighted=81` against `inlT=74`;
`--flags /d2inlT85` inlines it, and comparing the member by hand gives the same code, which leaves only one load
scheduled an `fmul` later. Moving the test into a nested `if` or writing `== true` scored higher still. Both functions are
drafts with the call written as Android has it.
