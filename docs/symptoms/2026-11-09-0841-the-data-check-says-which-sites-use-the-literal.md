# The data check tells which compares use a literal and which a header constant

Family: data

**Symptom:** try-func reports `data at 8 of .rdata is at both 870fd0 and 858624`: one of your local constants (here the
header's `static const float BILLS_EXTENSION_LIMIT = 1.0f`, a `__local_` in .rdata) is read at sites where the
original reads two different addresses, the file's own copy (870fd0) and the shared `__real@3f800000` (`fOne`, 858624).

**Try:** list the original's references to each address in the listing and write the literal `1.0f` at the sites that
read `fOne`, keeping the constant where it reads 870fd0. In `CAutomobile::ProcessSuspension` (`6afb10`, #273) the
three wheel loops read the constant and the roll tests the literal (Android has the opposite in the first loop); in
`ProcessControl` the water tests and the roughness test read the literal. `== 1.0f` against the literal is an integer
compare (2026-11-08-2024).
