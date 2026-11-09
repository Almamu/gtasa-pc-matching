#include "PlayerRelationships.h"
#include <stddef.h>
// the original's file works out Camera.h and handlingMgr.h's constants at startup (851cf0-851d90, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

CPlayerRelationshipRecorder *GetPlayerRelationshipRecorder()
{
    static CPlayerRelationshipRecorder *pRecorder;

    if (pRecorder == NULL)
        pRecorder = new CPlayerRelationshipRecorder;

    return pRecorder;
}

CPlayerRelationshipRecorder::CPlayerRelationshipRecorder()
{
    Flush();
}

CPlayerRelationshipRecorder::~CPlayerRelationshipRecorder()
{
    Flush();
}

void CPlayerRelationshipRecorder::Flush()
{
    for (int i = 0; i < 16; i++)
    {
        m_records[i].m_pPed = NULL;
        m_records[i].m_iType = 0;
    }
}

void CPlayerRelationshipRecorder::ClearRelationshipWithPlayer(const CPed *pPed)
{
    for (int i = 0; i < 16; i++)
    {
        if (m_records[i].m_pPed == pPed)
        {
            m_records[i].m_pPed = NULL;
            m_records[i].m_iType = 0;
            return;
        }
    }
}

void CPlayerRelationshipRecorder::AddRelationship(const CPed *pPed, const int iType)
{
    for (int i = 0; i < 16; i++)
    {
        if (m_records[i].m_pPed)
        {
            m_records[i].m_pPed = pPed;
            m_records[i].m_iType = iType;
        }
        return;
    }
}

uint8 CPlayerRelationshipRecorder::GetRelationshipWithPlayer(const CPed *pPed) const
{
    uint8 iType = 0;
    int i;

    for (i = 0; i < 16; i++)
    {
        if (m_records[i].m_pPed == pPed)
        {
            iType = m_records[i].m_iType;
            break;
        }
    }

    return iType;
}
