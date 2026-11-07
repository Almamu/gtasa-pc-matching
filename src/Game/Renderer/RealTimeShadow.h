// Partial: declarations are added as decompiled units need them.
#pragma once

class CPhysical;

class CRealTimeShadowManager
{
public:
    void DoShadowThisFrame(CPhysical *pPhysical);
};

extern CRealTimeShadowManager g_realTimeShadowMan;
