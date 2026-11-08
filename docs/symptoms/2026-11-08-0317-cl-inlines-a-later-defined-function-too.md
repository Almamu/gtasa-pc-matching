# cl inlines a function of the file that's defined after its caller

Family: calls

**Symptom:** a call the original keeps is inlined: `CReplay::RecordThisFrame` (`45e300`) gets the bodies of `sub_45bf90` and
`sub_45c070` (the BMX and bike packets' fill), 0x54 bytes more, while the original calls them and inlines only the smaller
ones beside them. The logging compiler scores them `early=74 weighted=52` against `inlT=74`, so `go=1`.

**Try:** nothing found. Moving their definitions below `RecordThisFrame` changed nothing: at `/O2` cl inlines across the
whole file, not only what's defined above. The function is a draft.
