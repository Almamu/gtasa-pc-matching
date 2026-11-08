# A switch's case blocks follow the source, with labels that share a body grouped

Family: flow

**Symptom:** the jump table is right but its targets are in another order (`$L28000 is at 64e5bb, the original's at
64e5c7`), in a switch whose cases each set a constant, two of them the same. Android's `CCarEnterExit::ComputeDoorFlag`
(`64e550`) lists RF 4, RR 8, LF 1, LR 2, WINDSCREEN 1 and comes out with the blocks 4, 8, 2, 1 (the two 1s merged into the
last one); the original has 1, 2, 4, 8. `ComputeOppositeDoorFlag` (`64e610`) and `IsCarDoorInUse` (`64ec90`) were the same.

**Try:** order the labels as the blocks are, and put the labels that share a body together:
`case CAR_DOOR_LF: case CAR_WINDSCREEN: ... case CAR_DOOR_LR: ... case CAR_DOOR_RF: ... case CAR_DOOR_RR: ...` matched all
three (as decompiling.md says, the blocks go by source order). LF then WINDSCREEN as separate cases with the same body
matched too, WINDSCREEN after RR didn't.
