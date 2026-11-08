# A constructor's unwind states stop at the last call that can throw

Family: classes

**Symptom:** a constructor's funclets undo only its first members (`CPedIntelligence::CPedIntelligence`, `607140`: the task
manager and the event handler), where yours has a state and an unwind action for every member with a destructor after
them (the event group, the scanners...).

**Try:** cl drops the states after the last call it thinks can throw. A member constructor defined earlier in the same file
that calls nothing but `extern "C"` functions and other such members counts as one that can't: with
`CEventScanner::CEventScanner` (`605300`, which calls `rand` and `CAttractorScanner::Clear`) defined above
`CPedIntelligence`'s constructor, the states after `CEventGroup`'s constructor (defined in another file) went away and it
matched.
