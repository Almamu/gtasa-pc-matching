# An inlined same-file callee's shape sets its caller's code

Family: calls

**Symptom:** a draft differs only around code cl inlined from a function defined in the same file (a block laid out
at the end instead of after a loop, a value reloaded into ecx instead of eax, two stores of an inlined initialiser in
another order), while the callee's own out-of-line copy already matches.

**Try:** vary the CALLEE's text (an early return instead of an if round the body, testing a member before taking it
into a local, the order of independent stores) and score the caller and the callee together; several forms keep the
callee matching. Matched this way: `CPlantMgr::_ColEntityCache_Update` (5dc510: `_ColEntityCache_Add` tests
`m_UnusedColEntListHead` before `pEntry = m_UnusedColEntListHead`), `CAudioEngine::Initialise` (5b9c60:
`AllocateChannels` returns -1 early when there aren't enough channels, `CAECutsceneTrackManager::Initialise` stores
TrackFlags before TrackID, and Android's `int` for `m_nAudioStreamClientHandle`, which the original stores as a dword).
`helpers/gp3b/bt.py`'s `run_file` scores whole-file variants (headers too) against several addresses at once.
