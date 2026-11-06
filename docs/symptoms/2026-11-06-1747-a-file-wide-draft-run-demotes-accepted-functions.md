# A file-wide --draft run demotes its accepted functions

Family: tools

**Symptom:** after `try-func.py src/<file> --draft` with no address (meant only to see what the draft build compiles to),
every row of that file in `config/matched/` says `nonmatching`, accepted ones included, though their asm is already gone.
The matching build still links, so nothing points at it until the list is read.

**Try:** give `--draft` an address and `--symbol`, always. If it has happened, accept each demoted function again
(`--accept` with its address): that writes `matching` back, and its asm is gone already. Seen on `baworld.c` (#343).
