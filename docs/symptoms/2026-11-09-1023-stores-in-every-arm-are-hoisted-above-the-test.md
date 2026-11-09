# Stores every arm of an if-chain makes are hoisted above its test

Family: flow

**Symptom:** two byte stores of the same constant come before an `if` / `else if` / `else` chain's first test, from a
callee-saved register (`push ebx` in the prologue, `mov bl, 0FFh`, `mov [gColourBottom.alpha], bl`, `fcomp`,
`mov [gColourTop.alpha], bl`, `fnstsw ax`), and no arm stores them. Written once before the `if`, cl does the same with
`al` and no `push ebx`, and a local `UInt8 alpha = 255;` is folded into the same. Seen in `NewTileRendererCB`
(53d950, #161).

**Try:** write the stores in every arm, as Android does (`gColourTop.alpha = 255;` after each arm's blue, and the
same for `gColourBottom`, in all four arms, nested ones included). cl hoists the identical stores out of the arms,
keeps the constant in `ebx`, and the function matched.
