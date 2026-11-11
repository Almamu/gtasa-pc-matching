# A negation scaled to radians is DEGTORAD of the negated angle

Family: floats

**Symptom:** the original negates an angle in degrees with `fchs` and then multiplies by pi/180 (`fmul [0x8595ec]`), where
Android's `x * -3.1415927f / 180.0f`, and `-(x) * 3.1415927f / 180.0f`, fold the sign into one `fmul` by -pi/180. Seen in
`CPostEffects::Fog` (704150), whose second ring turns the other way (#875).

**Try:** a degrees-to-radians macro whose parameter is in parentheses, `#define DEGTORAD(x) ((x) * PI / 180.0f)`, applied
to the negated angle: `DEGTORAD(-(i * 36.0f + gfFogAngle))` matched, and the first ring's `DEGTORAD(i * 36.0f + gfFogAngle)`
still does. The expansion's own parentheses round `-(...)` are what keep the `fchs`: `(-(x)) * (PI / 180.0f)` matches too,
and `-(x * PI / 180.0f)` (negated after the multiply) is 8 bytes off. See also
docs/symptoms/2026-11-11-1531-a-half-angle-in-radians-is-androids-degtorad-macro.md.
