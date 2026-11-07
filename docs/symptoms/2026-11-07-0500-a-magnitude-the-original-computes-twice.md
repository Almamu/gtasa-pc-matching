# A rope link's length the original computes twice

Family: floats

**Symptom:** `CRope::UpdateWeightInRope` (`5561b0`) comes out 0xa1 bytes short and with a frame 4 bytes larger, from Android's
`float DistBetweenLinks = (aCoors[Point] - aCoors[Point - 1]).Magnitude();` reused in the test and the scale. The original
subtracts and takes the square root again inside the `if`, before dividing `m_SegmentLength` by it.

**Try:** no local: `if ((aCoors[Point] - aCoors[Point - 1]).Magnitude() > m_SegmentLength)` and
`m_SegmentLength / (aCoors[Point] - aCoors[Point - 1]).Magnitude()` in the assignment, as `CRope::Update` writes its own
loop. Everything but one scheduling difference then matched (39 bytes, a draft for that).
