# Two if-chains on one value threaded into one

Family: flow

**Symptom:** each branch of an if-chain does its own calls and then loads the arguments of one more call before jumping to a
call shared by all the branches, and the registers those loads take don't follow the rotation from the code above them: in
`CMenuManager::CheckCodesForControls` the keyboard branch's third load takes `eax` where the rotation gives `ecx`, and the
mouse branch's loads are one register further on.

**Try:** two chains of the same tests, one after the other: the first with the calls each branch makes, the second with the
call they share. `cl` threads the second chain's tests into the first, but takes registers in the order it generated the
code: kb1, kb2, mouse1, joy1, then kb3, mouse2, joy2. One chain with all three calls in each branch gets every byte right
but those registers.
