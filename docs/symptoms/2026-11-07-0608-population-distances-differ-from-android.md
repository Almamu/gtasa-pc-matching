# CPopulation's removal distances aren't Android's

Family: game

**Symptom:** `try-func.py` says `data at 866c14 differs: 0000d242 against 00008242`, with the code right, in `CPopulation::ManagePed`,
and the same at `858ff4` and in `ManageObject`. Android's constants are for its own draw distance. PC removes a ped at 65.0 and
54.5 where Android has 105.0 and 75.5, and an object at 64.5 and 54.5 where it has 85.5 and 75.5. PC also has no test of
`GenerationDistMultiplier` against 0.0001.

**Try:** read what the bytes at that address hold as a float, and use that. The two sides of the message are the compiled value
first, little-endian.
