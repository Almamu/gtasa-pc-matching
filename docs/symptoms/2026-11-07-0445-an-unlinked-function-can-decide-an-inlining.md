# A function that isn't linked can decide what inlines in one that is

Family: calls

**Symptom:** a function matches, you take an unfinished one out of the file, and it stops matching, with a call where it inlined.

**Try:** Leave the unfinished one in, with a comment saying it isn't linked, and not under `#ifdef NONMATCHING`, as the matching
build has to see it. `CStats::DecrementStat` (`559fa0`) inlines `ProcessReactionStatsOnDecrement` only with both `IncrementStat`
and `ProcessReactionStatsOnIncrement` in Stats.cpp. Taking out either made it a call, though neither is called from it directly.
