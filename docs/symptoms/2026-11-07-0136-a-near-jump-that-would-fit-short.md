# A near jump where a short one fits

Family: flow

**Symptom:** the original has a `0f 84` near `je` to a target 0x76 bytes on, where cl gives the short `74 76`, and the rest is
the same. Seen in `CdStreamOpen` (`4067b0`, #8): the first exit of its search loop, which cl unrolls eight times, to the
code after the loop.

**Try:** nothing found. The loop as a `for` with a `break`, with the test in its condition, as a `while`, with a `goto`, an
`unsigned` index, the handle in a local, a non-static array, `/Ox`, `/G5`, `/G6` and `/d2inlS100` all give the short jump.
Left as a draft. (`CdStreamRead`'s near `je`s, by contrast, follow from a byte more in a `lea` before them.)
