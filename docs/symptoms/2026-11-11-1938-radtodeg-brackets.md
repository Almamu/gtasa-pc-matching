# RADTODEG's brackets

Family: floats

**Symptom:** a call argument `a + h * 180.0f / PI` (one `fmul` by the folded constant): the original adds `a` just before
the result is stored in its argument slot, ours right after the `fmul`.

**Try:** Android's `RADTODEG(x)` macro form, `((x) * 180.0f / PI)`: `ee.prot + (GetHeading() * 180.0f / PI)` matched
`CEntity::CreateEffects` (533790), as `DEGTORAD`'s brackets did for degrees to radians (#1723).
