# A caller's scheduling can depend on its callee being in the file

Family: calls

**Symptom:** `BoneNode_c::Limit` differed by five bytes in the matching build, `lea ecx, [esp + 0xc]` before `push ebx` where
the original has them the other way round, but compared clean with `--draft`, where the two functions it calls are compiled in
from `#ifdef NONMATCHING`. Nothing about the call itself is different.

**Try:** a function that won't match by a little and whose callees are drafts in the same file: run `try-func.py --draft` on it
before spending tries on it. It goes in as a draft, with a comment, until its callees match.
