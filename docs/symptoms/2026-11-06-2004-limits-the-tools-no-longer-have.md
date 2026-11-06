# Limits the tools no longer have

Family: tools

**Symptom:** a symptom file or a comment gives a workaround for a tool limit from before these were fixed: a `static` function
that `isn't in` the file, a `static` global or a funclet's name reading as `Microsoft (R) Optimizing Compiler`, `multiple
definition` of a C function or global against the asm's or between two files, a row with a `_?` name in `config/aliases/`, or
`try-func.py --all` failing on a draft.

**Try:** none of those need a workaround now. `static` functions are compared and placed, so write what the original had. C names
are also checked against labels, so references needn't be checked by hand, and a function needn't be accepted together with its
siblings. `--accept` refuses to run after a failed link, instead of writing bad rows.
