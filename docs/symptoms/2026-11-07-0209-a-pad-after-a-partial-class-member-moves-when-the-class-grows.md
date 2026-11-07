# A pad after a partial class's member moves when that class is filled in

Family: classes

**Symptom:** after a header's class gets its real members, a function in another file that was accepted long ago stops
matching, with one offset off by the growth: `CShotInfo::Update` (`739e60`) came out with `add ebx, 0x17c` for the
original's `0x130` once `EventGroup.h` declared `CEventGroup` in full (0x4c bytes, with its vtable), where it had been a
partial class with one function and no members.

**Try:** look for pads written as `[0x130 - 0x69]` after a member of that class. `CPedIntelligence` had
`CEventGroup m_eventGroup;` at 0x68 followed by `uint8 _pad69[0x130 - 0x69];`, which counted the empty class as one
byte. Write the pad from where the member really ends (`_padB4[0x130 - 0xb4]` here), or check `sizeof` with a
`typedef char check[sizeof(X) == n ? 1 : -1];` while the class is partial. `try-func.py --all` won't catch it once
`build.py` stops matching, as it compares against that build (it says so on stderr).
