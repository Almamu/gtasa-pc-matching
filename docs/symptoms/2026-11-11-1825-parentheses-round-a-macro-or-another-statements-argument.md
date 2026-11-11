# Parentheses round a macro call, or round another statement's argument, fix x87 order

Family: floats

**Symptom:** a float operand order or load placement that nothing in its own statement changes. Seen in
`BoneNode_c::EulerToQuat` (6171f0, #246: `quat` loaded into eax before the magnitude sum's z term) and
`CInterestingEvents::ScanForNearbyEntities` (605a30, #55: iTop's `y + radius` loaded as `fld y; fadd radius`).

**Try:** the call-argument parentheses search (`helpers/c181/pg.py`), which wraps macro calls' arguments too. EulerToQuat
matched with `rx = (DEGTORAD(euler->x));` and the same round ry and rz (all three needed: one or two were 6-8 bytes
off), parentheses round the macro's whole expansion five statements before the difference. ScanForNearbyEntities
matched with parentheses round iLeft's `Floor` argument, `CMaths::Floor(((m_ScanOrigin.x - m_fEventRadius) / 50.0f +
60.0f))`, three statements before the iTop sum that differed; wrapping iTop's own argument, both orders of its sum and
a radius local didn't. Both are parentheses round arithmetic, so natural code, not a FAKEMATCH.
