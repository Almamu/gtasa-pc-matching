// Partial: declarations are added as decompiled units need them.
#pragma once

class C2dEffect;
class CEntity;
class CMatrix;
class CPed;

class CPedAttractorManager
{
public:
    static const float ms_fSearchDistance;
    bool RemoveEffect(const C2dEffect *pEffect) const;
    bool HasEmptySlot(const C2dEffect *pEffect, const CEntity *pEntity);
    static bool IsApproachable(C2dEffect *pEffect, const CMatrix &mat, const int iSlot, CPed *pPed);
};

CPedAttractorManager *GetPedAttractorManager();
