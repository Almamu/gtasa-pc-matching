# A bracketed negation plus a constant

Family: floats

**Symptom:** the original negates a value and then adds a constant (`fld d; fchs; ...; fadd [0.05]`), where Android's
`0.05f - d` and `-d + 0.05f` both load the constant first (`fld [0.05]; fsub d`), and `-(d - 0.05f)` subtracts first and
negates after (`fsub [0.05]; fchs`). The wrong form can also flip a dot product's x term elsewhere in the function.

**Try:** brackets round the negation, `(-d) + 0.05f` (or `0.05f + (-d)`): cl then keeps the negation and adds. That
matched `CTaskComplexWalkRoundCar::ComputeRouteRoundSmallCar` (6544f0), fixing its loop's x term too.
