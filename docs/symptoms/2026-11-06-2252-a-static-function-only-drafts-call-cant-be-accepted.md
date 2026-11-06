# A static function only drafts call can't be accepted

Family: tools

**Symptom:** a `static` helper compiles to the original's bytes in the draft build, but in the matching build it isn't in
the object at all, since its callers are all under `NONMATCHING` and cl drops a `static` function nothing calls.
`rwSetHierarchyRoot` (`baframe.c`, #360) is called only by `_rwFramePurgeClone`, a draft.

**Try:** put it under `NONMATCHING` with its callers, record it with `--draft`, and say in its comment that it matches.
It can be accepted with the first of its callers that is. Making it external to accept it now would be a FAKEMATCH.
