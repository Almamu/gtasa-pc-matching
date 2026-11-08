# A comparison stored into a bit field: `mov eax, 1` is an int `?:`

Family: flow

**Symptom:** a float comparison whose result goes into a 1-bit field is materialised as `mov eax, 1` / `xor eax, eax`
before `and al, 1`, where `bit = a < b;` (or `? true : false`) gives `mov al, 1` / `xor al, al`, 3 bytes shorter. Seen in
CVehicle's constructor (`6d5f10`) for `bCanPark = CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.0f`.

**Try:** `a < b ? 1 : 0`, an int: the constructor matched. In the same constructor, chained assignments store right to
left (`OldLane = NewLane = 0` stores `NewLane` first, as CAutoPilot's `InvertDirOldLink = InvertDirNewLink = 1` does), and
in `DoHeadLightEffect` (`6e0a50`) `colR = colG = 150;` put the value in the register the original pushes as green.
