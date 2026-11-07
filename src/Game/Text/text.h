// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

// PC's text is a byte a character: the labels of the functions here take char * (Pc) where Android's take GxtChar *
class CText
{
public:
    char *Get(const char *Ident);
    void Unload(uint8 bKeepMissionPack);
    void Load(bool8 bKeepMissionText);
};

// defined in text.cpp
extern CText TheText;
char *GxtCharToAsciiForSaveLoad(char *pInString);
