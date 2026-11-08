# modff and powf are math.h inlines over doubles

Family: floats

**Symptom:** a float helper calls `__CIpow` and `_modf` with the operands on the x87 stack as doubles, and stores the
results back with `fst dword ptr` into slots it reuses (an argument's), so it reads like a function written with
`double`s: `FTrunc` (`50a0a0`, #26). Writing it with `double` locals, `pow` and `modf` gave `fsub qword`/`fmul qword`
against double constants where the original has `fsub dword [5.0f]`, and a `float` value with a `double` integer part
left out the original's `fst` of the integer part.

**Try:** Android's `float` code as it is, with `powf(10.0f, digits + 1)` and `modff(doComplete5, &doComplete5i)`:
this compiler's `<math.h>` defines both for C++ as inlines that convert to `double`, call `pow`/`modf` and convert back
(`*_Y = (float)_Di`), which is where the `fst`s come from. It matched, and Android's `doComplete5 /= 10.0f` came out as
the original's `fmul` by 0.1.
