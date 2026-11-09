# A call's result in a local keeps the arms' pushes apart

Family: flow

**Symptom:** several arms of an if/else chain end in the same call (`matrix.RotateY(...)`), and the original pushes the
argument in each arm (`push ecx; fstp [esp]; jmp call`), with one arm pushing through an integer register
(`fstp [esp + 14h]; mov eax, [esp + 14h]; push eax`); yours merges the `push ecx; fstp [esp]` into one shared tail and
comes out 0x20 bytes short. Seen in `CAutomobile::UpdateWheelMatrix` (`6aa290`, #273), six `ASin` arms and one `ATan2`.

**Try:** the odd arm's value in a local first. `float fTiltAngle = CMaths::ATan2(...); matrix.RotateY(fTiltAngle);`
(Android has a `fTiltAngle` local there too) makes that arm push from the stack, and cl then leaves the other arms'
pushes where they are. The function matched.
