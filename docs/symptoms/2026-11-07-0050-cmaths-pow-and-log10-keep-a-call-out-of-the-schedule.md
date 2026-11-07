# CMaths::Pow and Log10 schedule differently from a cast of pow and log10

Family: floats

**Symptom:** a `call __CIpow` with float constants after it (`fsub dword ptr [fOne]`), and an integer instruction from
the next statement scheduled between the call and the `fsub`: `call __CIpow; test edi, edi; fsub dword ptr [fOne]` in
`CAESmoothFadeThread::Service` (`4eed10`), where `test edi, edi` starts the next statement's unsigned to float conversion.

**Try:** Android's `CMaths::Pow(10.0f, x) - 1.0f` and `CMaths::Log10(...) * 20.0f` (`Maths.h`, which return
`powf`/`log10f`). `pow(10.0, x) - 1.0f` gives double constants after the call (`fsub qword`), and
`(float)pow(10.0, x) - 1.0f` gives the right constants but `fsub` straight after the call, ahead of `test edi, edi`. With
the inline float wrappers the `10.0f` still loads as the double `10.0` (`fld qword`), and the order matches. Using
`CMaths::Eq` in the same file also emits its own out-of-line copy, which is the original's at `4eea80`.
