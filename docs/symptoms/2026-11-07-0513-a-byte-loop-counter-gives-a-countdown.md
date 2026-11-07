# A byte loop counter gives a separate countdown

Family: loops

**Symptom:** a loop with a constant trip count keeps two counters, one going up and used in the body, and one going down
from the trip count that ends the loop (`dec ebx; jne`, or a stack slot set to `0x19` and decremented), where the build
compares the counter with the bound (`cmp esi, 5; jl`) and frees a register or a slot.

**Try:** an 8-bit counter, as Android's DWARF often has: `uint8 d` in `CMenuManager::ProcessMissionPackNewGame` and `int8
OptionOrderToDisplay` in `DrawContollerScreenExtraText` matched, where `int` didn't. The frame size and register choice
around the loop follow from it.
