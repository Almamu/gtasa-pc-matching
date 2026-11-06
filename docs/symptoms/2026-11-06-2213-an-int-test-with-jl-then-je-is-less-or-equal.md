# An int test with jl then je is < 0 || == 0

Family: flow

**Symptom:** a loop leaves on an int result with `test eax, eax` / `jl` / `je` to the same target, where `if (r <= 0) break;`
compiles to one `jle`, 2 bytes shorter. Seen in `CNetworkPC::RecvBytes` (`59cd10`, #202) after `recv`.

**Try:** `if (received < 0 || received == 0) break;` matched, marked FAKEMATCH (#491). Two early returns (`if (r < 0) return r; if (r == 0) return 0;`)
give the `jl`/`je` too but a second epilogue, so the function grows.
