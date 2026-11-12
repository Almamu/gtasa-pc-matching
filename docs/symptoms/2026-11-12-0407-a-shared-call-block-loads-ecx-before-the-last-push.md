# A call block cl shares between branches sets ecx before its last push

Family: calls

**Symptom:** before a `thiscall` the original pushes the first argument and then sets ecx (`push esi; mov ecx, eax`), and
cl gives `mov ecx, eax; push esi`, only at one callee's calls: the constructor shared by the walk and default cases of
`CTaskComplexUseClosestFreeScriptedAttractor::CreateFirstSubTask` (639530), the two `g_fx.AddWheelSpray` calls of
`CVehicle::AddWheelDirtAndWater` (6d2d50). Calls to other functions in the same functions come out in the original's order.

**Seen:** in small tests, two identical `new A(p, 0)` in a switch (which cl merges into one call block) and two
`g_fx.Spray(this, ...)` calls differing in one argument (merged into one call with the argument pushed in each branch)
both get ecx first; a lone call, or two calls to the same constructor with a different first argument (`new A(0, 0)` and
`new A(p, 0)`), get the push first. No source form tried gave the original's order at a shared call, so neither draft
moved: the original's two calls must have differed in something cl looks at before it merges them.
