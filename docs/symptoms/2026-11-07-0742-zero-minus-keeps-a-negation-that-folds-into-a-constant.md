# 0.0f - x keeps a negation that would fold into a constant

Family: floats

**Symptom:** the original has `fchs` and then `fmul` by a constant (`-(a + b) * PI / 180`), and every way of writing a
negation gives one `fmul` by the negated constant instead. Seen in `CPostEffects::Fog`'s second ring (#40):
`(i * 36.0f + gfFogAngle) * -3.1415927f / 180.0f`, `-(...) * 3.1415927f / 180.0f`, `-(...) * (3.1415927f / 180.0f)`,
`(...) / -180.0f * 3.1415927f` and `-(...) / 180.0f * 3.1415927f` all fold the sign into `-pi/180`.

**Try:** `(0.0f - (i * 36.0f + gfFogAngle)) * 3.1415927f / 180.0f` gives `fchs; fmul [pi/180]`. It's a FAKEMATCH (#875):
the original was probably a degrees-to-radians helper applied to a negated angle.
