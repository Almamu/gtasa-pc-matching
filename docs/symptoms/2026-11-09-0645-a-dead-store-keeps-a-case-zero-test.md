# A case 0 that does nothing still has its own test

Family: flow

**Symptom:** the original's small switch starts with `sub eax, 0; je end` before its `dec eax; je` chain, although case
0 goes where the default goes. `case 0: break;`, `case 0: default: break;` and moving the case last all leave the
`sub eax, 0` out. Seen in `CAERadioTrackManager::UpdateRadioVolumes` (4ea010, #128) on `m_ActiveSettings.BassSetting`.

**Try:** give case 0 a statement the optimiser drops: `case BASS_NORMAL: bInvertBass = FALSE; break;`, with Android's
unused `bInvertBass`, matched, and so did `fRadioVolume += 0.0f;`. Marked FAKEMATCH (#1196), as what case 0 really did
isn't known.
