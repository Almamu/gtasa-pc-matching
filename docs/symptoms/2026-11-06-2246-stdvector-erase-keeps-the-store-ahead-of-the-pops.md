# std::vector's erase keeps the store ahead of the pops

Family: order

**Symptom:** exits of a function set the return value before all of their `pop`s (`mov eax, 1; pop edi; pop esi; pop ebp; pop
ebx; pop ecx`), where yours has it among them (`pop edi; pop esi; mov eax, 1; pop ebx`).

**Try:** Look for a real `std::vector` iterator call. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. A
function with three locals and four exits gets the second form as it stands, and the first once one arm calls
`v.erase(v.begin())` on a `std::vector<int>`, with `v.size()` there instead still giving the second. Its `return 0` exit
isn't affected (`pop edi; pop esi; pop ebp; xor eax, eax; pop ebx; pop ecx`). A hand-written one-pointer iterator did not do
it, passed by value to an inline function, with a copy constructor, or also returned by value, so what about `erase` causes
it isn't known.
