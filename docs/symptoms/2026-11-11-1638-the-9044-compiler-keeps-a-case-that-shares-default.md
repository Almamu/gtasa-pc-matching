# The 9044 compiler keeps a case that shares default's block in its jump table

Family: switch

**Symptom:** the original's switch has a jump table whose last entry is the default's target (`dec ecx` / `cmp ecx, 3` /
`ja default` / `jmp [table]`), where cl makes a `dec`/`je` chain one case shorter. Seen in `_rwCPUGetCPUName` (`80d680`,
cpuext.c, #380), AMD family 6: the SDK object's labels show `case 4:` and `default:` are one block (`$L20467`), and cases
1 and 2 another. With `case 4: default:` cl drops case 4, as it goes to the default anyway, which leaves three cases and
a chain.

**Try:** giving case 4 a body of its own (the same `strcpy` as default) brings back the table and the function's size,
as cl merges the two identical blocks only after building it, but the blocks there then load the string with ecx and
edx swapped, so it stays a draft. In the same function, a flag whose slot the original shares with a later local (the
frame packs locals whose lifetimes don't overlap) took that slot once the later locals were declared in the inner block
where they're used; declaring them at the top, in any order, gave the flag another slot.
