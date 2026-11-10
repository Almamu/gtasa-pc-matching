# A divisor kept in a local becomes a reciprocal multiply

Family: floats

**Symptom:** the original divides twice by the same float, keeping it on the x87 stack (`fld K; fdiv st(0), st(1)`,
then `fdivrp st(1), st(0)`), where yours has one `fdivr` of `1.0f` and two `fmul`s, and a `1.0f` constant the original
doesn't use (`try-func.py` reports the constant's data as differing). Seen in `CAEStreamingChannel::UpdatePlayTime`
(`4f18a0`, #134) with `float bytesPerMs = (float)m_frequency * 0.004f;` then `393216.0f / bytesPerMs` and
`(float)playPos / bytesPerMs`.

**Try:** write the divisor out in each division, `393216.0f / ((float)m_frequency * 0.004f)` and
`(float)playPos / ((float)m_frequency * 0.004f)`. cl still computes it once and keeps it on the stack, but divides by it
twice, as the original does, and the function matched.
