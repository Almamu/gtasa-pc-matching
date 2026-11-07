# The order of flag declarations decides which one holds the zero

Family: locals

**Symptom:** a run of `bool` flags initialised at the top of a block comes out as immediates (`mov byte ptr [esp + 0xe], 0`
three times, `mov bl, 1`), where the original zeroes one register and copies it into the others: `xor bl, bl; mov byte ptr
[esp + 0xf], 1; mov byte ptr [esp + 0x14], bl; mov byte ptr [esp + 0xe], bl`. Seen in `CEventGroup::Add` (`4ab420`, #86),
with Android's `bTriggerLookAt, bInformRespectedFriends, bInformGroup, bWillRespond` order.

**Try:** permute the declarations. Of the 24 orders only `bInformGroup = false; bWillRespond = true;
bInformRespectedFriends = false; bTriggerLookAt = false;` matched: the flag that lives in a register (`bl`) is declared
first and the others copy it, in declaration order. Orders starting with `bInformGroup` were 2 to 12 bytes off; any other
first flag left nearly 300 bytes different. A short script that rewrites the block and runs `try-func.py` for each order
takes about a second a try.
