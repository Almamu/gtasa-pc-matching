# A call to a function whose label doesn't have its name is refused until the next build

Family: tools

**Symptom:** the bytes match but `try-func.py` says `?GetPrice@CShopping@@SAHI@Z went to getShoppingItemPrice`, or
`?BuyCarMod@@YAXI@Z went to ZN9CShopping3BuyEji_0`, and `--accept` refuses, in `CShopping::Buy`.

**Try:** accept the callee, run `build.py`, and try again: its label goes with its asm, so there's nothing left to disagree with. If
the callee can't be accepted, the caller has to wait. `IsValidModForVehicle` shows the worst case, as the labels of
`GetWheelUpgrade` and `GetNumWheelUpgrades` are swapped: the one called `GetWheelUpgrade` takes one argument. A draft's aliases have
to say so by hand.
