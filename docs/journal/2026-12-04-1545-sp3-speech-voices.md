# 2026-12-04: speech: the voices of BMYPIMP, WMYSGRD, SBFYSTR, SWFYSTR, VBFYST2, VWMOTR1 and Maccer (GTA_FIXES, from SilentPatch, sp3, #5007)

**Done.** SilentPatch's voice fixes (SilentPatch for GTA SA, MIT, by Silent, used with his permission), rewritten as
plain source under `GTA_FIXES`: "WMYSGRD, BMYPIMP, VBFYST2 and Maccer now have voices", "SBFYSTR and SWFYSTR now have
their correct voices" and "VWMOTR1 now uses his correct lines when getting mugged".

**Cause, in our source and data.**
- *BMYPIMP, WMYSGRD.* `CFileLoader::LoadPedObject` looks peds.ide's voice names up with
  `CAEPedSpeechAudioEntity::GetVoice`, whose gen table spells two of them otherwise: peds.ide's `VOICE_GEN_BMYPI` is
  `VOICE_GEN_BYMPI` there, `VOICE_GEN_WMYSGRAD` is `VOICE_GEN_WMYSGRD`. The lookups fail (-1): no voice. SilentPatch
  retries the two calls (5b75ab, 5b75bd) with the table's spelling.
- *SBFYSTR, SWFYSTR.* peds.ide gives them `VOICE_GEN_SBFYST` and `VOICE_GEN_SWFYST`, other models' voices, though the
  table has `VOICE_GEN_SBFYSTR` and `VOICE_GEN_SWFYSTR` with sound banks of their own. SilentPatch corrects that exact
  line in `LoadPedObject`'s sscanf (5b749d).
- *VBFYST2, VWMOTR1.* In `gGenSpeechLookup` (GenSpeech.h), VBFYST2's lines are under four misspelt contexts that no
  code asks for (`CONTEXT_GEN_CHA`, `RUN_FROM_FIGH`, `SAVE`, `SHOCKE`) while the real ones (`CHAT`, `RUN_FROM_FIGHT`,
  `SAVED`, `SHOCKED`) are empty for it: banks 0-4, 5-9, 10-11 and 12-13 against 255. VWMOTR1's being-mugged lines
  (118-120) are under `MUGGING`, a mugger's context, and `MUGGED` is empty. SilentPatch moves them at start-up.
- *Maccer.* `GetVoiceAndTypeForSpecialPed` finds a special model's voice by name in `gSpecialPedVoiceNameLookup`;
  Maccer's entry, with his voice (`VOICE_GNG_MACCER`, gang), is named "macca", but the model is maccer (gta3.img has
  maccer.dff, no macca), so he had none. SilentPatch puts "maccer" in a free slot.

**The change.** Under `#if defined(GTA_FIXES)`: `GetVoice` also takes the two peds.ide spellings; `LoadPedObject`
corrects the SBFYSTR/SWFYSTR line before the lookup; `CAEPedSpeechAudioEntity::FixSpeechLookups`, called at the end
of `StaticInitialise`, moves a voice's lines from each misspelt context (and VWMOTR1's from MUGGING) when the right
one is empty, as SilentPatch does; the special-ped name is "maccer" (a rename where SilentPatch adds an entry: no
model is called macca).

**Checked** with a headless probe (the Linux port with the side-by-side scene hook, built with `GTASA_FIXES` on and
off), at a scene's start:
- the models' voices: WMYSGRD (71) -1 without the fix, 203 (`VOICE_GEN_WMYSGRD`) with it; BMYPIMP (249) -1, 33
  (`VOICE_GEN_BYMPI`); SBFYSTR (256) 93 (SBFYST's), 94; SWFYSTR (257) 125 (SWFYST's), 126; VBFYST2 (244) 141 in both;
- the table: VBFYST2's `CHAT` 255 and `CHA` 0..4 without, `CHAT` 0..4 and `CHA` empty with; VWMOTR1's `MUGGED` empty
  and `MUGGING` 118..120 without, the other way round with;
- the special peds: no "maccer" entry without; with, slot 21, voice 23 (`VOICE_GNG_MACCER`), gang.
The voices weren't heard: the headless build has no audio output.

**Next.** #5007's list: the weather conversations.
