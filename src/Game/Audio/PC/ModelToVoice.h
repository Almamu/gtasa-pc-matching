// Partial: from the DWARF; declarations are added as decompiled units need them. The tables are defined in
// AEPedSpeechAudioEntity.cpp.
#pragma once

#include "../../Core/dma.h"

extern char gSpecialPedVoiceNameLookup[45][20];
extern Int16 gSpecialPedVoiceLookup[45][3];
extern short gModelVoiceLookup[1][5];
// gSpeechContextLookup's rows: the global context, then its context for each speech ped type (column m_PedType + 1),
// then how long (ms) before it can be said again. Real name unknown: Android has the literal
#define SPEECH_LOOKUP_REPEAT_TIME 6  // real name unknown
extern short gSpeechContextLookup[360][8];
extern UInt32 gGlobalSpeechContextNextPlayTime[360];
