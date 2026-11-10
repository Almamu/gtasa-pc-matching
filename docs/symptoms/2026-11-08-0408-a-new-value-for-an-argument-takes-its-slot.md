# A value worked out from an argument takes that argument's slot

Family: locals

**Symptom:** the same code with one stack slot off: the original keeps a float worked out late in the function in an
argument's slot (`[esp + 0x38]`) where yours uses another argument's (`[esp + 0x3c]`). In
`CCarCtrl::FindAngleToWeaveThroughTraffic` (4325c0, #27) Android writes the heading halfway between the car's and the
wanted one back into `CarOrientation`, and the original keeps it in `Direction`'s slot.

**Try:** assign it to the argument whose slot the original uses (`Direction = Direction + OrientationDiff * 0.5f;` and
the rest in terms of `Direction`). cl doesn't give an argument's slot to another variable here, so the slot shows which
one the source wrote.
