# Min and max written as if/else reuse the arguments' slots

Family: locals

**Symptom:** a function that sorts two float arguments into a minimum and a maximum has a smaller frame in the original
than in yours (`sub esp, 0ch` against `sub esp, 14h`), and keeps one of each pair in an argument's slot: each arm loads one
argument onto the FPU and copies the other over an argument with `mov` (`CTheScripts::HighlightImportantArea`, `485e00`).

**Try:** write both arms out, `if (X1 > X2) { MinX = X2; MaxX = X1; } else { MinX = X1; MaxX = X2; }`, where Android
assigns the defaults first and only swaps in the `if`. The same function also needed `if (CentreZ <= -100.0f) Temp.z =
...; else Temp.z = CentreZ;` in place of reassigning `CentreZ` and copying it once, which kept `CentreZ` on the FPU with an
`fcom` where the original has an `fcomp` and a `mov` in the `else`. `HighlightImportantAngledArea` (`485ef0`) matched with
the same `Temp.z` form.
