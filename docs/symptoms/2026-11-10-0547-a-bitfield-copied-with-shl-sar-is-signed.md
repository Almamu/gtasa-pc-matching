# A one-bit field copied with shl/sar 7 is signed

Family: data

**Symptom:** copying a one-bit field to another object's same field comes out in the original as `shl dl, 7 / sar dl, 7`
before the `xor` / `and 1` / `xor` merge. Ours has no shifts. A call argument read from the next bit is
`and cl, 2 / shr cl, 1` in the original, where ours is `shr cl, 1` and then `and ecx, 0FFFFFF01h`. Seen in
`CEventKnockOffBike`'s `From` (`4afdd0`) and `Clone` (`4b7590`, Events.h's inline), #36, with the fields declared
`uint8 m_bWasDriver : 1; uint8 m_bForce : 1;`. `bool` fields give the same code as `uint8`.

**Try:** declare the fields `int8 : 1`. `From`, `Clone` and `AffectsPed`, which tests and sets the bits, all match with
`int8` for both, and don't match with only the first one signed. Compare the other bitfields' declarations when one of
them was decompiled from a function that only tests or sets a bit: those don't show the signedness.
