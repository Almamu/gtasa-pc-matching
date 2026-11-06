# Division by a constant becomes a multiply

Family: floats

**Symptom:** the asm multiplies by a constant that isn't a round number, `fmul` by `0x3ADA740E` (1/600) in
`CGridRef::GetGridRefPositions`, where Android's source divides by `600.0f`.

**Try:** write the division. `(Coors.x + 3000.0f) / 600.0f` compiled to `fmul` by `__real@3ada740e` at `/O2` and matched,
so a `fmul` by an odd reciprocal is likely a `/` in the source.
