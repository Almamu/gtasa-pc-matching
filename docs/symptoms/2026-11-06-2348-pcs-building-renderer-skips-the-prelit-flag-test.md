# PC's building renderer skips the prelit flag test

Family: game

**Symptom:** `CCustomBuildingRenderer::AtomicSetup` and `IsCBPCPipelineAttached` (0x5D7F00, 0x5D7F40) never read the
geometry's flags: they go straight to `GetExtraVertColourPtr(geometry)` and `geometry->preLitLum` (+0x30). Android's source
first tests `(flags & (rxGEOMETRY_PRELIT2 | rxGEOMETRY_PRELIT)) == both`. `IsCBPCPipelineAttached` also compares the
building pipe's ID (0x53F2009C) before the day-and-night one's (0x53F20098), the other way round from Android, and
`CCustomBuildingRenderer::Update` calls `sub_5d6830(0)` after `UpdateDayNightBalanceParam`, which Android doesn't.

**Try:** drop the flag test, compare the IDs in the asm's order and add the call: all seven of #224's functions then
matched on the first try. `sub_5d6830` (CustomBuildingDNPipeline.cpp's chunk) steps `m_bCameraChange` modulo 16 and stores
its argument in `m_AtmDNWorkingIndex`; Android has no such function, so it keeps its placeholder.
