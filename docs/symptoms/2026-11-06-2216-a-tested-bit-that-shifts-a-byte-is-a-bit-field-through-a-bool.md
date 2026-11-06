# A tested bit that shifts a byte is a uint16 bit field read through a bool

Family: classes

**Symptom:** a flag is tested with `mov cl, byte ptr [esi + 4] / shr cl, 1 / test cl, 1`, where ours has `test cl, 2`. The inlined
copies of `CAnimBlendSequence::GetKeyFrame` do this, in `CVehicleAnimGroup::ComputeAnimDoorOffsets` (`6e3d10`) among them. Android's `uint16 m_bitsFlag` with `(m_bitsFlag & 2) != 0` gives `test`, and so do a `uint8` or `bool` bit field, or
`(m_bitsFlag >> 1) & 1` in any of seven forms.

**Try:** a `uint16` bit field, converted to `bool` on its way to the test: an inline `bool` getter returning the field
matched, and so did a `bool` local. Testing the same field directly gives `test cl, 2` again.
