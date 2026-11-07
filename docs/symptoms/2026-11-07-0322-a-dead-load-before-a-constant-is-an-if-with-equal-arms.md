# A dead load before a constant came from an if with two equal arms

Family: flow

**Symptom:** the original loads a member and never uses it, as `mov eax, [ebp + 0x18] / xor esi, esi`, and the second instruction
is also a jump target of the code that does test that member. A plain `iOffsetType = 0` leaves the load out, and everything
after it is 3 bytes off (`CTaskUtilityLineUpPedWithCar::GetLocalPositionToOpenCarDoor`, 0x64fc10).

**Try:** an `if` on the member whose arms are the same, `if (a == 1 || a == 2) x = 0; else x = 0;`: the arms merge after the
load has been committed to. A `switch` with one `default` changed the layout, and a dead local gave nothing. See #712.
