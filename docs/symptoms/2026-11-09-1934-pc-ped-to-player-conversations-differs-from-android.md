# PC's ped-to-player conversations differ from Android's

Family: game

**Symptom:** `CPedToPlayerConversations::Update` (`43b0f0`, #33), copied from Android, had an extra `cmp byte ptr [N], bl / jne` after `PedIsReadyForConversation`. Where the player gives a dismissive answer, it also compared the ped type with two constants, but the original calls `CPedType::IsFemaleType` three times.

**Try:** drop Android's `!CGangWars::bGangWarsActive` from the opening test, since PC peds open conversations during gang wars too. Write `CPedType::IsFemaleType(m_pPed->GetPedType())` where Android has `== PEDTYPE_PROSTITUTE || == PEDTYPE_CIVFEMALE`. Both matched.
