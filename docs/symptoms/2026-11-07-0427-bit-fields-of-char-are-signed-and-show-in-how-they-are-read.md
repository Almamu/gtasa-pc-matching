# Bit fields of `char` are signed, which shows in how they're read

Family: classes

**Symptom:** a one-bit field passed to a `bool` parameter reads `and cl, 4 / shr cl, 2` where ours has `shr cl, 2` and an
`and ecx, 0xffffff01` (three bytes longer), or a field passed to a `uint8` parameter reads `shl cl, 4 / sar cl, 7`. Both were
in `CTaskSimpleAnim` and `CTaskComplexPlayHandSignalAnim`, whose Android headers say `uint8`.

**Try:** a signed type, `int8 m_bFoo : 1`, as measured on 13.00.9466 at `/O2` for bit 2 of a byte:

| Field type | Into a `bool` | Into a `uint8` | Into an `int` |
|---|---|---|---|
| `unsigned char`, `bool` | `shr cl, 2 / and ecx, 0xffffff01` | the same | `shr ecx, 2 / and ecx, 1` |
| `char` | `and cl, 4 / shr cl, 2` | `shl cl, 5 / sar cl, 7` | `shl cl, 5 / movsx edx, cl / sar edx, 7` |
| `unsigned int` | `shr ecx, 2 / and ecx, 0xffffff01`, on a dword load | the same | `shr ecx, 2 / and ecx, 1` |

A `uint16` field is ruled out by its writes, which go through `movzx cx, al` and a word load. Writes and tests of the bit are
the same for all the byte-sized types, so only a read that converts shows it.
