// Partial: declarations are added as decompiled units need them.
#pragma once

class CPed;
class CVector;

class CAccident
{
public:
    CPed *m_pInjuredPed;
    bool m_bBeingDealtWith;
    bool m_bHealed;
    CAccident(CPed *pPed)
        : m_pInjuredPed(pPed),
          m_bBeingDealtWith(false),
          m_bHealed(false)
    {
    }
    bool IsFree() const;
};

class CAccidentManager
{
public:
    void ReportAccident(CPed *pInjuredPed);
    CAccident *GetNearestFreeAccident(const CVector &vPos, bool bCorpseMustHaveHead);
    CAccident *GetNearestFreeAccidentExceptThisOne(const CVector &vPos, CAccident *exclude, bool bCorpseMustHaveHead);
    int ComputeNoOfFreeAccidents() const;
};

CAccidentManager *GetAccidentManager();
