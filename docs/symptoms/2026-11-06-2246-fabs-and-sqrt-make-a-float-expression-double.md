# fabs and sqrt make a float expression double

Family: floats

**Symptom:** a `QWORD PTR __real@...` constant in a float function: a double 1.0 or a double 0.01 where you have a float one.

**Try:** They return `double`, so the constant is promoted. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`.
`fabs(x) > 0.01f` does `fcomp QWORD PTR __real@3f847ae140000000` and `fabsf(x) > 0.01f` `fcomp __real@3c23d70a`. `1.0f /
sqrt(x)` does `fdivr QWORD PTR` of the double 1.0 and `1.0f / (float)sqrt(x)` `fdivr` of the float one.
