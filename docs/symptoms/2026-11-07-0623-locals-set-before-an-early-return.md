# Locals Android sets after an early return are set before it

Family: locals

**Symptom:** the original stores a function's defaults (a bank slot, volume offsets, a frequency variance, a sound ID of
-1) into the frame right after the prologue, before the first test that can return, where Android's source sets them after
its sound bank check. Written as Android has it, cl sets them after the check and the stores come later, with a different
frame. Seen in `CAEPedAudioEntity::HandleLandingEvent` (`4e18e0`), `HandlePedSwing` (`4e1a40`) and `HandlePedHit`
(`4e1cc0`).

**Try:** initialise them at their declarations: `short SwingSoundID = -1; float fSwingVolumeOffset = 0.0f,
fSwingFrequencyScaling = 1.0f;`. The stores then come in declaration order. A value that's only set later in the original
(`HandlePedHit`'s `AttackedSoundID = -1`) stays an assignment where Android has it. `HandleLandingEvent` and
`HandlePedSwing` matched (#124).
