# PC adds a float to the leader's cruise speed in CreatePoliceChase

Family: game

**Symptom:** `CCarCtrl::CreatePoliceChase` (42c2b0, #27) has `movzx` of `AutoPilot.CruiseSpeed`, `fild`, `fadd` of a
float 10 and a call to `__ftol2` where Android's `pLeader->AutoPilot.CruiseSpeed += 10;` gives an integer `add al, 0Ah`.

**Try:** `pLeader->AutoPilot.CruiseSpeed += 10.0f;` on PC. The same function also tests the collision count as
`if (Num != 0) { delete pNewCopCar; return false; } else { ... return true; }`: the else has to stay a block, as the
event built in it is destroyed at its end, and a plain fall-through after the `if` moved its destructor.
