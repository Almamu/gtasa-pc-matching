# A one-character initialiser zero-fills from the second byte

Family: data

**Symptom:** a `char buf[16]` holding a one-character string is zeroed from byte 1 (`mov [esp + 1], eax`, `[esp + 5]`,
...) with the character stored on its own (`mov byte ptr [esp + 8], 20h`), where `= " "` copies the literal's two bytes and
zeroes from byte 2. Seen in `CCustomRoadsignMgr::CreateRoadsignAtomic`'s `dummyLine` (#293).

**Try:** `char buf[16] = {' '};`. It matched.
