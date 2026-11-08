# A while loop before a call keeps it a call

Family: calls

**Symptom:** a `std::vector` `push_back` straight after a search loop inlines where the original calls it. In
`CPedAttractor::SetTaskForPed` (`5eeca0`) the logging compiler gave `push_back` `weighted=67` against `inlT=74` after
`for (it = v.begin(); it != v.end(); it++) { if (*it == p) { v.erase(it); break; } }`, and the two `push_back`s then
inlined and tail-merged, 8 bytes over. `std::find` instead brought the call back, but left an extra `it != end` test.

**Try:** the same search as a `while` loop: `it = v.begin(); while (it != v.end()) { if (...) { ...; break; } it++; }`
compiles the loop to the same bytes and leaves the call after it a call. `SetTaskForPed` and `CPedAttractor::BroadcastArrival`
(`5eef80`) both matched that way. It fits [the do-loop finding](../decompiling.md#calls-and-inlining-calls) (`weighted`
depends on the last loop before the call). `RegisterPed`, whose `erase` the original does inline, keeps its `for`.
