// Partial: declarations are added as decompiled units need them.
#pragma once

class C2dEffect;
class CEntity;

class CPedAttractorManager
{
public:
    bool RemoveEffect(const C2dEffect *pEffect) const;
    bool HasEmptySlot(const C2dEffect *pEffect, const CEntity *pEntity);
};

CPedAttractorManager *GetPedAttractorManager();
