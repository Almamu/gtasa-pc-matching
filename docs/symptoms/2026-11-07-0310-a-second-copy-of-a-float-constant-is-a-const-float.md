# A second copy of a float constant is a file-level const float

Family: data

**Symptom:** `data at 0 of .rdata is at both 871c14 and 871c18`, with both holding the same float: the code's right, but the original
reads one literal from two addresses, and cl keeps only one `__real@` per value. Or a literal that should be `fOne` goes to
some other address that holds 1.0.

**Try:** `const float unk_871c14 = 0.002f;` at file level. cl doesn't fold it into a `__real@`: reads go to the variable's own
symbol, which `--accept` links as `__local_<file>_unk_871c14`. `CTrailer::ProcessControl` and `ProcessEntityCollision` matched this
way, with a placeholder name, as Android has only the literal. `try-func.py --all` says `__real@3b03126f goes to 871c18, and to 858f44 from
another function` if a literal is left in that the original has as one of these: the file had five such constants in a row, right after
its other `.rdata`.
