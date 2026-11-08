# A two-value test that compiles to dec / sub is a switch

Family: flow

**Symptom:** the original tests a value against two constants with `dec eax / je` and `sub eax, 2 / jne`, where yours has
`cmp eax, 1 / je` and `cmp eax, 3 / jne`. Seen in `D3D9AtomicMatFXInstanceCallback` and
`D3D9WorldSectorMatFXInstanceCallback` (`8160a0`, `816120`, #341, `effectPipesD3D9.c`), which test a material's effect for
`rpMATFXEFFECTBUMPMAP` or `rpMATFXEFFECTBUMPENVMAP`. `_rwD3D9MaterialMatFXHasBumpMap` (`815e30`) next to them, which tests the
same two values, has the `cmp` form, so the callbacks don't call or inline it.

**Try:** `switch (matFXData->flags) { case rpMATFXEFFECTBUMPMAP: case rpMATFXEFFECTBUMPENVMAP: ... }` in the callbacks: both
matched. Written as a switch, `_rwD3D9MaterialMatFXHasBumpMap` itself comes out 0xb bytes short; with `==` / `||` it matches.
