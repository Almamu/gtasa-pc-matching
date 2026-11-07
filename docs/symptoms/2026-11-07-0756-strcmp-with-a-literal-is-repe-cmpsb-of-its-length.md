# strcmp with a literal is repe cmpsb of its length

Family: data

**Symptom:** `mov edi, offset string / lea esi, [buffer] / mov ecx, 10h / xor edx, edx / repe cmpsb` where `memcmp` of the
same length gives `mov ecx, 4 / ... repe cmpsd`.

**Try:** `strcmp(buffer, "literal")`: `cl` knows the length, and compares that many bytes, the terminator included.
`getDvdGamePath` (`win/osw.cpp`) has it with `"GTA_SAN_ANDREAS"`, 16 bytes.
