# A constant index into a global gets recorded against the label before it

Family: tools

**Symptom:** `CCheat::IsCheatActive(37)` matched in `CTrafficLights::LightForCars1`, and `config/aliases/` then held
`?m_aCheatsActive@CCheat@@2PAEA,unk_969112 + 23`. The array's at `969130`, and the original reads `96914e`, so the index was
wrong: with a constant index only the sum is compared, so any index and base that add up pass on their own.

**Try:** read the alias file after accepting. A global with `+ n` in it means the base is wrong, or the index is. Here Android's
37 is this build's 30 (`TRAFFICLIGHTS_CHEAT`). `try-func.py --all` also compares the name across the files that use it.
