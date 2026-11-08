# strcpy of a one-character string is a word store

Family: data

**Symptom:** the original writes a one-character string into a local array with two byte stores,
`mov byte ptr [esp+64h], 5Dh` / `mov byte ptr [esp+65h], 0`, where Android's `strcpy(TempString, "]");` gives one
`mov word ptr [esp+64h], 5Dh` (`CHud::DrawWanted`, `58d9a0`, #185). `char TempString[20] = "]";` doesn't compile beside it.

**Try:** assign the elements: `TempString[0] = ']'; TempString[1] = '\0';`, which matched.
