# A bool set in a switch's cases is only threaded when nothing joins its paths

Family: flow

**Symptom:** after a `switch` that sets a flag, the original jumps from inside each case straight to the code the flag leads to,
while ours keeps the flag in a register (`xor bl, bl`, a `mov bl, 1` in each case) and tests it after the switch. Seen in
`CTaskComplexLeaveCar::CreateNextSubTask` (`6419f0`, #31), whose cases set `bPassengerBlocking` and `iNewTargetDoor` before
`if (bPassengerBlocking || !IsRoomForPedToLeaveCar(...))`.

**Try:** keep the blocked path free of other stores. Android's `bPassengerBlocking = pPassenger || (flags & 4);
iNewTargetDoor = CAR_DOOR_RF;`, and the same with `if (...) bPassengerBlocking = true;`, keep the register, as the door's store
joins both paths. With the door first the jumps are threaded, but the `mov edi, door` is scheduled ahead of the tests. With
`if (...) bPassengerBlocking = true; else iNewTargetDoor = ...;` it matched (FAKEMATCH #983).
