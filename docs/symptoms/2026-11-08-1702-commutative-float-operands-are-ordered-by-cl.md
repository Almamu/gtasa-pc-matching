# cl picks the order of a float sum's operands itself

Family: floats

**Symptom:** a sum of two products, `a * k1 + b * k2`, is evaluated in the other order from the original, and writing it
the other way round in the source, or either factor first, or as a chain of subtractions, changes nothing. In
`CHud::DrawPlayerInfo` (`58eaf0`, #185) the weapon icon's x, `RsGlobal.screenWidth - (HUD_X(32.0f) + RsGlobal.screenWidth
* 0.17343046f)`, matches, but the ammo's x, the same sum plus `HUD_X(47.0f) * 0.5f`, is evaluated `HUD_X(32.0f)` first,
where the original does `screenWidth * 0.17343046f` first: 4 bytes in a 0xff0-byte function.

**Try:** nothing found yet, so the function is a draft. Since source order doesn't reach it, the original must have
differed in the shape of the expression, not the order: a local, a cast, or another macro. Changing the spelling of the
`HUD_X` macro in one place (`RsGlobal.screenWidth / 640.0f * 32.0f`) changed the whole function's frame, so look for
the difference near the start of the function too.
