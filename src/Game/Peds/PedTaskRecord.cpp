#include "PedTaskRecord.h"
#include "Ped.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "../Task/TaskBasic.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (8515c0-851660, #383)
#include "../Vehicles/handlingMgr.h"

CPedScriptedTaskRecordData::CPedScriptedTaskRecordData()
{
    m_iCommandType = -1;
    m_pEvent = NULL;
    m_pTask = NULL;
    m_pPed = NULL;
    m_iStage = 3;
}

CPedScriptedTaskRecordData CPedScriptedTaskRecord::ms_scriptedTasks[128];

void CPedScriptedTaskRecordData::Flush()
{
    if (m_pPed)
    {
        m_pPed->CleanUpOldReference((CEntity **)&m_pPed);
    }

    m_pPed = NULL;
    m_pEvent = NULL;
    m_pTask = NULL;
    m_iStage = 3;
    m_iCommandType = -1;
}

void CPedScriptedTaskRecordData::Set(CPed *pPed, const int iCommandType, const CEventScriptCommand *pEvent)
{
    Flush();

    m_pPed = pPed;
    m_pPed->RegisterReference((CEntity **)&m_pPed);
    m_iCommandType = iCommandType;
    m_pEvent = pEvent;
    m_pTask = NULL;
    m_iStage = 0;
}

void CPedScriptedTaskRecordData::Set(CPed *pPed, const int iCommandType, const CTask *pTask)
{
    Flush();

    m_pPed = pPed;
    m_pPed->RegisterReference((CEntity **)&m_pPed);
    m_iCommandType = iCommandType;
    m_pEvent = NULL;
    m_pTask = pTask;
    m_iStage = 1;
}

void CPedScriptedTaskRecordData::SetAsAttractorScriptTask(CPed *pPed, const int iCommandType, const CTask *pTask)
{
    Flush();

    m_pPed = pPed;
    m_pPed->RegisterReference((CEntity **)&m_pPed);
    m_iCommandType = iCommandType;
    m_pEvent = NULL;
    m_pTask = pTask;
    m_iStage = 5;
}

void CPedScriptedTaskRecordData::SetAsGroupTask(CPed *pPed, const int iCommandType, const CTask *pTask)
{
    Flush();

    m_pPed = pPed;
    m_pPed->RegisterReference((CEntity **)&m_pPed);
    m_iCommandType = iCommandType;
    m_pEvent = NULL;
    m_pTask = pTask;
    m_iStage = 4;
}

void CPedScriptedTaskRecordData::AssociateWithEvent(CEventScriptCommand *p)
{
    m_pEvent = p;
    m_iStage = 0;
}

void CPedScriptedTaskRecordData::AssociateWithTask(CTask *p)
{
    m_pEvent = NULL;
    m_pTask = p;
    m_iStage = 1;
}

int CPedScriptedTaskRecord::GetVacantSlot()
{
    int iVacantSlot = -1;

    for (int i = 0; i < 128; i++)
    {
        if (ms_scriptedTasks[i].IsVacant())
        {
            iVacantSlot = i;
            break;
        }
    }

    return iVacantSlot;
}

CPedScriptedTaskRecordData *CPedScriptedTaskRecord::GetRecordAssociatedWithEvent(CEventScriptCommand *p)
{
    CPedScriptedTaskRecordData *pRecord = NULL;

    for (int i = 0; i < 128; i++)
    {
        if (ms_scriptedTasks[i].m_pEvent == p)
        {
            pRecord = &ms_scriptedTasks[i];
            break;
        }
    }

    return pRecord;
}

CPedScriptedTaskRecordData *CPedScriptedTaskRecord::GetRecordAssociatedWithTask(CTask *p)
{
    CPedScriptedTaskRecordData *pRecord = NULL;

    for (int i = 0; i < 128; i++)
    {
        if (ms_scriptedTasks[i].m_pTask == p)
        {
            pRecord = &ms_scriptedTasks[i];
            break;
        }
    }

    return pRecord;
}

// Also tried (gp3b, whole-file variants): IsVacant written as `!a && !b && !c`, `!(a || b || c)`, an if/return
// true/false, early returns, or m_pPed first, with Flush's stores in three orders: 3 off at best (the early-return
// forms break IsVacant's or Flush's own copy).
// Also tried (gp3b, 2026-11-12, batch variants, ~150 compiled): every gen.py generator (break/return, else forms, arm
// flips, sinks/hoists, tail merges, swaps, brackets round every call of each callee, 1-8 valued-locals probes), `r` vs
// the array at every subset of the m_pEvent/m_pPed sites, `continue` on a vacant slot (with `r` declared before or
// after), a pointer local, the vacancy test spelled out on `r` or on the array, `!r.m_pPed`, the m_pPed test as `!=
// NULL` with Flush in the else, and the event test first: 3 off at best (the same), 14+ otherwise.
// Draft, but outside #ifdef NONMATCHING: cl only emits the inline copy of CPedIntelligence::HasEvent (608320) for
// this function, so the matching build compiles it. Its asm is still what's linked (2026-11-11-1551).
// Three bytes long. The original keeps m_pEvent in ecx from the vacancy test and tests it again without a load, while m_pPed
// is loaded a second time after `cmp [m_pPed], edi`. With `r` for the vacancy test as well, m_pEvent is shared but the
// compiler jumps past the test of m_pPed that follows, moving that block; with ms_scriptedTasks[i] there, as here, nothing
// else differs but m_pEvent is loaded twice. Tried without change: the test spelled out, IsVacant as if/return either way
// round, == false, a bool local, an empty if, a CPed * local and accessors.
// Also tried (#241, 2026-11-11): the call-argument parentheses search.
// Also tried (p3a, 2026-11-12): `r` for the vacancy test with the array for the m_pPed test, and the array for the
// m_pEvent test and argument: 202 bytes or worse.
void CPedScriptedTaskRecord::Process()
{
    for (int i = 0; i < 128; i++)
    {
        if (!ms_scriptedTasks[i].IsVacant())
        {
            CPedScriptedTaskRecordData &r = ms_scriptedTasks[i];

            if (r.m_pPed == NULL)
            {
                r.Flush();
            }
            else if (r.m_pEvent)
            {
                CPedIntelligence *pPedIntelligence = r.m_pPed->GetPedIntelligence();
                r.m_iStage = 0;
                if (!pPedIntelligence->HasEvent((const CEvent *)r.m_pEvent))
                    r.Flush();
            }
            else if (r.m_pTask)
            {
                if (r.m_iStage == 5)
                {
                    if (CScriptedBrainTaskStore::GetTask(r.m_pPed) != r.m_pTask)
                        r.Flush();
                }
                else if (r.m_iStage == 4)
                {
                    CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(r.m_pPed);
                    if (pPedGroup == NULL ||
                        pPedGroup->GetGroupIntelligence()->GetTaskScriptCommand(r.m_pPed) != r.m_pTask)
                        r.Flush();
                }
                else
                {
                    CPedIntelligence *pPedIntelligence = r.m_pPed->GetPedIntelligence();
                    if (pPedIntelligence->GetTaskActive() == r.m_pTask)
                        r.m_iStage = 1;
                    else if (pPedIntelligence->GetTaskEventResponse() == r.m_pTask ||
                             pPedIntelligence->GetTaskPrimary() == r.m_pTask ||
                             pPedIntelligence->GetTaskDefault() == r.m_pTask)
                        r.m_iStage = 2;
                    else if (pPedIntelligence->HasTaskSecondary(r.m_pTask))
                        r.m_iStage = 6;
                    else
                        r.Flush();
                }
            }
        }
    }
}

int CPedScriptedTaskRecord::GetStatus(const CPed *pPed, const int iCommandType)
{
    int iStatus = -1;

    for (int i = 0; i < 128; i++)
    {
        const CPedScriptedTaskRecordData &r = ms_scriptedTasks[i];
        if ((iCommandType == -1 || r.m_iCommandType == iCommandType) && r.m_pPed == pPed)
        {
            iStatus = r.m_iStage;
            break;
        }
    }

    return iStatus;
}

int CPedScriptedTaskRecord::GetStatus(const CPed *pPed)
{
    bool bStatus = false;

    for (int i = 0; i < 128; i++)
    {
        const CPedScriptedTaskRecordData &r = ms_scriptedTasks[i];
        if (r.m_pPed == pPed)
        {
            bStatus = true;
            break;
        }
    }

    return bStatus;
}
