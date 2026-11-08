# A function compiled without optimisation

Family: tools

**Symptom:** the original opens `push ebp; mov ebp, esp`, keeps `this` at `[ebp - N]` and reloads it before every
use, and calls trivial inlines out of line (`dummy_4F4CA0`, `dummy_41BD80`, `sub_41bd50` for `CTimer::GetTimeStep`),
so Android's code compiled at `/O2` looks almost nothing like it (16% of the instructions). Seen in
`CAutomobile::ProcessCarWheelPair` (`6a4ec0`, #273). The functions around it in the file are optimised.

**Try:** `#pragma optimize("", off)` before the function and `#pragma optimize("", on)` after it. With Android's code it
came to 93%, and it then matched once PC's own differences were in (a `MIN` and an `if` written another way, two
assignments and a product in another order, and a statement written in both branches, as nothing gets merged). The out-of-line
inlines it calls have IDA's names (`fsin`, `fcos`, `fpow`, `CHandlingData__isNotRearDriveVehicle`), so the name check
needs Android's names on them as second labels.
