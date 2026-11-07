// Partial: declarations are added as decompiled units need them.
#pragma once

class C2dEffect;

class CPedAttractorManager
{
public:
    bool RemoveEffect(const C2dEffect *pEffect) const;
};

CPedAttractorManager *GetPedAttractorManager();
