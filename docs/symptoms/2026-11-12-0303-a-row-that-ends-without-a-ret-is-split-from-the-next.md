# A row that ends without a `ret` or `jmp` is the first half of the next row's function

Family: tools

**Symptom:** a draft that should be close compiles to more bytes than its config/functions.csv row and fails on the size
alone. Its row's asm/text file ends on an ordinary instruction (544100's ends on `push ecx`, an argument for a call
that comes later) with no `ret` or `jmp` after it, so it runs straight on into the next row, a `sub_` that nothing calls.
IDA cut `CPhysical::ApplySpringDampeningOld` this way at its `fstp` after that push: 544100 (0x44) and sub_544144 (0x13c).

**Try:** compile the draft with `try-func.py SOURCE ADDRESS --symbol ... --flags /DNONMATCHING` once the two rows are one,
as that compares without recording anything. If it matches across the merged size, the rows are one function: merge them
in config/functions.csv and config/link.txt, concatenate the asm files (externs merged, the second file's own labels
kept), and check the build still says `matches` before accepting. Rows in config/rewritten.csv end in junk too, as the
crack left bytes after a `ret` there, so they aren't this case. The same scan over every other draft found no more, nor
did looking for calls or a first `jmp` into the middle of another game or RenderWare row.
