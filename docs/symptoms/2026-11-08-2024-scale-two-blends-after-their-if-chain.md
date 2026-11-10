# Two values kept on the FPU stack across an if/else chain

Family: floats

**Symptom:** the original keeps two floats on the FPU stack through every arm of an `if`/`else if`/`else` (`fld 1.0`,
`fld 0.0` in the constant arms, the computed pair in the last), then after the join `fxch st(1)`, `fmul [blend]`,
`fstp`, `fmul [blend]`, `fstp`; yours stores one or both to the stack in each arm, and multiplies by the blend where
they're used. Seen in `CBike::ProcessRiderAnims` (`6b7280`, #274), with `fLeanFwdBlend` and `fLeanLeftBlend` and
Android's `SetBlendAmount(fBlendMult * fLeanFwdBlend)` at each use.

**Try:** scale both once after the chain (`fLeanFwdBlend *= fBlendMult; fLeanLeftBlend *= fBlendMult;`, then
`SetBlendAmount(fLeanFwdBlend)`), and set them in the same order in every arm, the one that ends up deeper on the stack
first (`fLeanFwdBlend = 0.0f; fLeanLeftBlend = 1.0f;`). Both were needed: the function then matched.
