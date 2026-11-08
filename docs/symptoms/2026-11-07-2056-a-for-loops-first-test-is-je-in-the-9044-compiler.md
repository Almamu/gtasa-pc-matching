# The 9044 compiler tests a for loop's first iteration with je

Family: loops

**Symptom:** the original enters a `for (n = 0; n < count; n++)` over an unsigned count with `test eax, eax` / `je` before
the `xor` of the counter, and cl 13 with `test` / `jbe` after it. Seen in #341: `_rwD3D9LightsEnable` (`D3D9lights.c`,
756600), whose loop over `NumLightsToDisable` is the SDK object's (48 build 9044) bytes. An `if (count)` around the plain
for loop gives both tests, as the original has for the next loop, over `NumLightsToEnable`.

**Try:** `if (count) { n = 0; do { ... } while (++n < count); }` gives the original's code, a FAKEMATCH (#1032).
