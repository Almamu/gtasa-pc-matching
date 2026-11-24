# After a failed build, copy the compact exe over `build/gta_sa_original.exe` before trusting try-func

Family: tools

**Symptom:** `build.py` ends in `doesn't match` (`build/gta_sa_original.exe doesn't match config/gta_sa.sha256 ... 687
bytes differ`) because a dual or equivalent function linked from `src/` changed, and you want try-func's word on what
the change costs. try-func only warns (`the last build didn't match, so this compares against that, not the
original`) and compares against that file, which is the build's own output: it holds the compact exe's bytes only when
the build matches (the decompiling.md row on `build/doesnt-match`), and here it holds the changed function's new bytes.

**Try:** to measure a change against the original while the build fails, copy `deps/compact/gta_sa_compact.exe` over
`build/gta_sa_original.exe` and run try-func then. nol2 (#3592) did this to measure #3587 merged onto main 7e6d864f5:
`CCam::Process_DW_BirdyCam` (51b850) differed by 687 bytes against the compact exe, from #3587's Camera.cpp
declarations. Main's own Camera.cpp matched, so the
Camera.cpp hunks were taken out of #3587 (crJ measured them later, #3596). A later `build.py` that matches writes the
file again.

acc2 (#3994) met it while measuring two friends that cost Stats.cpp a symbol. The build differed at 55a780 and 51a740,
and a later try-func's "0 failed" compared against that failed build, so it meant nothing until the compact exe was
copied back (or a build matched again).
