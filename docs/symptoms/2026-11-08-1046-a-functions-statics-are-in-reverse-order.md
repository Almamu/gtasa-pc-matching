# A function's statics are in the data in reverse order

Family: data

**Symptom:** a draft's link stops at `__local_..._?NAME@?..@4MA` for several statics of one function, and two of them
hold the same value, so the value alone can't say which label each is.

**Try:** they're laid out in reverse declaration order. In `Automobile.cpp` (#273), `VehicleDamage`'s `VEH_DAMAGE_TEMPACT_DOTLIM`
(0.4) and `_IMPLIM` (0.1), declared in that order, are at `8d31c8` and `8d31c4`; `HydraulicControl`'s `HYDRAULIC_STICK_ROTATE_ANGLE`
(-PI/4) and its three `TRIGGER_MOVEMENT_` statics are at `8d31bc` down to `8d31b0`; `ProcessEntityCollision`'s `TEST_CAR_LINE_COL_MIN_CHANGE`
and `_MAX_CHANGE` are at `8d3200` and `8d31fc`. So `ProcessControlInputs`'s `HB_REARSTEER_TURN_FRAC` and `_RETURN_FRAC`, both 0.9, are `8d3208` and
`8d3204`.
