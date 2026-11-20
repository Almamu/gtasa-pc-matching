# A switch's compare chain takes the switch statement's column, an if-chain the condition's

Family: flow

**Symptom:** libGTASA compares one value against several constants, and Android's text has an if/else-if chain where
the compares sit at a bare statement column (the `if`'s keyword column), not inside the condition.

**Try:** write a `switch`. Under r15c a switch's compare chain gets the switch statement's column, and an if-chain gets
the condition's column (`\tif (` puts it at 6), as
[11-14-0403](2026-11-14-0403-a-select-whose-row-is-at-a-keyword-column-is-a-switch.md) found for a single select.
`CVehicle::ProcessWheelRotation` (6d1230, epi4 #3576, a lead on #3403): the compares are at 1383:2,
every return is on one row (1398:2), and the DWARF has `WheelPitchIncrement` (1381, with a location). An r15c splice of
this gives libGTASA's rows:

```cpp
float WheelPitchIncrement;

switch (WheelState)
{
case WS_SPINNING:
    WheelPitchIncrement = -1.1f;
    break;
case WS_LOCKED:
    WheelPitchIncrement = 0.0f;
    break;
default:
    WheelPitchIncrement = -DotProduct(WheelSpeed, vecForward) / fRadius;
    break;
}

return WheelPitchIncrement;
```

Android's if-chain puts the compares on the condition's column, and explicit `WS_ROLLING`/`WS_SKIDDING` cases with no
`default` change the code. Ours is already a switch, but it returns from the cases where libGTASA has the located local
and one return row. cl's bytes for this form haven't been measured. Under cl 13 a long sparse switch can need
an if-chain to get PC's compare order
([11-16-0428](2026-11-16-0428-a-compare-chain-in-case-order-is-an-if-else-chain-where-android-has-a-switch.md)), so
measure before landing.
