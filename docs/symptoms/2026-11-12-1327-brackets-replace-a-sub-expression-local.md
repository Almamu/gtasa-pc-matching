# Brackets round a sub-expression do what a local for it did

Family: floats

**Symptom:** a function matches only with a local that holds part of an expression (`float secs = (float)ms / 1000.0f;`
in `CAEWaveDecoder::SetCursor`, 5033c0; `float fShininess = pData->GetfShininess();` before `* unk_86be90` in both
building pipelines' `CustomPipeRenderCB`, 5d6480 and 5d77d0). Without the local, cl 13 schedules the x87 code
differently (SetCursor gets a `push ecx` frame for the `fild`; the pipelines multiply by the second constant before the
1/255, so the two `fmul [mem]` read each other's constants and try-func reports `data at 86be90 differs`).

**Try:** drop the local and bracket the sub-expression it held, at the call site when it's arithmetic
(`(long int)(((float)ms / 1000.0f) * ...)`, with Android's early return: matched), or in the getter's return when it's
an inline (`GetfShininess() { return (cfShininess * (1.0f / 255.0f)); }`: both pipelines matched with the plain call,
every other user still matches, and the CarEnvMap RenderCB draft moved 991 -> 994 bytes). The same lever as the
header-getter brackets of 2026-11-11-1900 and the quotient brackets of #1835.
