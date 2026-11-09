# A switch or an if chain, from the compare order

Family: flow

**Symptom:** in `CPedToPlayerConversations::Update` (`43b0f0`, #33), Android's `switch` on the gang ped types gave `cmp eax, 7 / je; cmp eax, 8 / jle; cmp eax, 0x10 / jle`, where the original has `cmp eax, 7 / je; cmp eax, 9 / jl; cmp eax, 0x10 / jle`. Android's two `if (m_Topic == 8)` / `if (m_Topic == 9)` gave `cmp eax, 8 / jne` and `cmp eax, 9 / jne`, where the original has `sub eax, 8 / je; dec eax / je`. Android's `Hours >= 7 && Hours <= 19` gave `cmp al, 7 / jb; cmp al, 0x13 / ja`, where the original has `cmp al, 0x14 / jae; cmp al, 6 / jbe`.

**Try:** each the other way round. `if (Type == PEDTYPE_GANG1 || (Type >= PEDTYPE_GANG3 && Type <= PEDTYPE_GANG10))` for the switch, a `switch (m_Topic)` with `case 8`, `case 9` and the rest under `default` for the two `if`s, and `Hours < 20 && Hours > 6` for the clock. All three matched. A `switch` over two neighbouring values comes out as `sub` and `dec`. `cl` compares in the order written and doesn't swap `>=` for `>` with the constant changed.
