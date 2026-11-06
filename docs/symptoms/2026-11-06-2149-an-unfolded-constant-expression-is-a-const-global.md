# A constant expression left unfolded means a const global

Family: data

**Symptom:** the original works out a sum of constants at run time: `fld 1.0 / fsub [871d50]` in
`cTransmission::CalculateDriveAcceleration`, where the literal `1.0f - 0.6667f` compiles to one folded constant. The static
initializer at `853ce0` does the same with `fld [858630] / fdiv [871d48] / fstp [c1cb54]`.

**Try:** an operand that isn't a literal. `unk_871d4c`, `unk_871d50` (0.42f and 0.6667f, with 50.0f before them) sit in a row
in `.rdata` apart from the pool of `__real` constants, so declare them `extern "C" const float` as placeholders, as
Android has them as bare literals with no name. Reading one of those isn't folded, and the expression then comes out as it
does in the original.
