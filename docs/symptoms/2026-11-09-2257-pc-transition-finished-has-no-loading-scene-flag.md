# PC's CEntryExit::TransitionFinished doesn't set bLoadingScene

Family: game

**Symptom:** the original has no `mov byte ptr [bLoadingScene], 1` and `0` around its first `CStreaming::LoadAllRequestedModels(false)`, where Android sets `bLoadingScene` to `true` before the call and back to `false` after. Seen in `CEntryExit::TransitionFinished` (`4404a0`, #28).

**Try:** leave both stores out, which matched. PC also tests `g_interiorMan.Update()` without Android's `== true`.
