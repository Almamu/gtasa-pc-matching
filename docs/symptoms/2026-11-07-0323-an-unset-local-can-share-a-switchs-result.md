# An unset local in a switch with no default reads an argument's slot, and that's all it takes

Family: locals

**Symptom:** a jump table's default target does `mov esi, [esp + 0x54]`, loading an argument the function has already dealt
with, and the value then goes through a second `switch` (`CTaskUtilityLineUpPedWithCar::GetLocalPositionToOpenCarDoor`, 0x64fc10).

**Try:** take it for what it is: a local set only by some cases, with no `default`. It matched at once with `int iOffsetType;`
set in the cases and tested by the next `switch`. The animations no case names really do read whatever is there.
