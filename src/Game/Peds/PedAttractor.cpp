#include "PedAttractor.h"
#include <stdio.h>
#include "Ped.h"
#include "PedGeometryAnalyser.h"
#include "PedIntelligence.h"
#include "pedplacement.h"
#include "../Core/General.h"
#include "../Core/World.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../Renderer/2DEffect.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskGoTo.h"

std::vector<const CTask *> CPedAttractor::ms_tasks;

// inline on PC: the attractor's constructor has their bodies
inline void CPedAttractorManager::ComputeEffectPos(const C2dEffect *pEffect, const CMatrix &mat, CVector &vPos)
{
    vPos.FromMultiply(mat, pEffect->m_posn);
}

inline void CPedAttractorManager::ComputeEffectUseDir(const C2dEffect *pEffect, const CMatrix &mat, CVector &vUseDir)
{
    vUseDir = Multiply3x3(mat, CVector(pEffect->attr.q.m_useDir));
}

inline void CPedAttractorManager::ComputeEffectQueueDir(const C2dEffect *pEffect, const CMatrix &mat,
                                                        CVector &vQueueDir)
{
    vQueueDir = Multiply3x3(mat, CVector(pEffect->attr.q.m_queueDir));
}

inline void CPedAttractorManager::ComputeEffectForwardDir(const C2dEffect *pEffect, const CMatrix &mat,
                                                          CVector &vForwardDir)
{
    vForwardDir = Multiply3x3(mat, CVector(pEffect->attr.q.m_forwardDir));
}

// inline on PC: AbortPedTasks has its body, and its out-of-line copy is with Ped.cpp's (5e95b0)
inline void CPedTaskPair::Flush()
{
    m_pPed = NULL;
    delete m_pTask;
    m_pTask = NULL;
    m_iSlot = -1;
}

// inline on PC: RegisterPed and the broadcasts have their bodies
inline int CPedAttractor::ComputeFreeSlot() const
{
    return m_arrivedPeds.size();
}

inline int CPedAttractor::GetNoOfRegisteredPeds() const
{
    return m_arrivedPeds.size() + m_attractPeds.size();
}

inline void CPedAttractor::ComputeAttractTime(const int iSlot, bool bHasArrived, float &fAttractTime) const
{
    if (bHasArrived)
        fAttractTime = m_fAchieveQueueShuffleTime;
    else
        fAttractTime = m_fAchieveQueueTime;
}

// inline on PC, though ComputeAttractPos and ComputeAttractHeading call their out-of-line copies (5e9600 and 5e9640,
// with Ped.cpp's)
inline float CPedAttractor::ComputeDeltaPos() const
{
    return CGeneral::GetRandomNumberInRange(-m_fDeltaPos, m_fDeltaPos);
}

inline float CPedAttractor::ComputeDeltaHeading() const
{
    return CGeneral::GetRandomNumberInRange(-m_fDeltaHeading, m_fDeltaHeading);
}

bool CPedShelterAttractor::IsAtHeadOfQueue(CPed *pPed) const
{
    return true;
}

void CPedShelterAttractor::ComputeAttractHeading(const int iSlot, float &fAttractHeading) const
{
    fAttractHeading = CGeneral::GetRandomNumberInRange(0.0f, TWOPI);
}

void CPedAttractor::ComputeAttractPos(const int iSlot, CVector &vAttractPos) const
{
    if (m_pEffect)
    {
        const CVector &vPos = m_vPos;
        const CVector &vDir = m_vQueueDir;
        vAttractPos = vPos - vDir * (float)iSlot * m_fSpacing;
        if (iSlot != 0)
        {
            vAttractPos.x += ComputeDeltaPos();
            vAttractPos.y += ComputeDeltaPos();
        }
    }
}

void CPedAttractor::ComputeAttractHeading(const int iSlot, float &fAttractHeading) const
{
    if (m_pEffect)
    {
        CVector vDir;
        if (iSlot == 0)
            vDir = m_vUseDir;
        else
            vDir = m_vQueueDir;
        fAttractHeading = CGeneral::GetRadianAngleBetweenPoints(vDir.x, vDir.y, 0.0f, 0.0f);
        if (iSlot != 0)
            fAttractHeading += ComputeDeltaHeading();
    }
}

#ifdef NONMATCHING
// (x8g, 2026-11-14) No getter for X8's nodes: everything the DWARF inlines ahead of fDist is a reference getter
// (GetPosition), the effect helpers with CVector(const RwV3d &) and DotProduct, all as written here. With the
// original's text (#2394: `-DotProduct(n, vv)`, `DotProduct(n, vPedPos) + d`, `DotProduct(w, n)`, constant-first
// compare) it's 15 bytes; d as `-(DotProduct(n, vv))`, `(-DotProduct(n, vv))` or `0.0f - DotProduct(n, vv)` the same,
// `-DotProduct(vv, n)` 21.
// (clangcol, 2026-11-14) The original's DWARF and line columns give its text (r15c clang on candidates gives the
// same rows): `float d = -DotProduct(n, vv);` (the negation folds into fDist's subtract; PC's fchs/fadd show it),
// `const float fDist = DotProduct(n,vPedPos) + d;` (its one operator at 1765:44, after the call), `const float fDot =
// DotProduct(w, n);` (that inline's v1 has a location, r0 = &w, which r15c gives only for (w, n): n lives in
// registers) and `CPedGeometryAnalyser::WANDER_PATH_CLEAR == CPedGeometryAnalyser::IsWanderPathClear(...)` (the call's
// row at 1775:57, after the constant). Written so, fDot sums as the original (y, z, x) and only fDist's sum is off
// (z, y, x against z, x, y): 15 bytes. Its x product needs to rank above its y one, [$T+0] + 2 n.x > [tv334+0] + 2 n.y
// (the GetPosition temporary $21 ranks a008, tv334 8008): one or two more front-end symbols ahead of fDist (unused
// ints anywhere before it) or two more C2 temporaries (brackets round fDist's and d's right-hand sides) give that, but
// then fDot's x and z products swap (4 bytes), an order set after the commute (whose fDot lines read y, x, z in
// every case). 96 combinations of those brackets, the compare's order and 0-2 extra symbols give only 15 or 4 bytes.
// The written-out form below stays the closest.
// (near8, 2026-11-14) No front-end symbol can make up swaps' 9 (below): with fDot as DotProduct, n.x ($22) and w.z ($16)
// are first-pass numbers while n.z ($227) and w.x ($224) come from the later pass, so k symbols numbered ahead of w.z
// add 3k to both sides of 2 w.z + n.z > w.x + 2 n.x, k between w.z and n.x add k to the left and 3k to the right, and
// k after n.x add k to both; only later-pass numbers between w.x and n.z (10 of them; n.y and vv.y sit there now) would
// do. Measured: 1-19 unused ints at the top give 4 or 15 bytes, 1-15 just ahead of fDot the same. That form (fDist as
// `d + DotProduct(n, vPedPos)`) also sums fDist's products z, y, x where the original sums z, x, y. In the written-out
// form here all six are first-pass (n 14/16/18, w 24/26/21), and y > z > x with n.z loaded first needs
// 52 < n.z + 2 w.z < 58 with w.z < n.z = 18, which no shift of w.z alone gives.
// (swaps, 2026-11-14) With fDot as DotProduct(n, w) and fDist as `d + DotProduct(n, vPedPos)` (or `... + d`), all
// three of fDot's products load as the original's (n.z first) and only their sum order is off: y, x, z against y, z, x
// (15 bytes). A product ranks as its higher operand plus twice the lower (+30h), so the original's order needs
// 2 w.z + n.z > w.x + 2 n.x in symbol numbers; here w.z is $16 and n.x $22 (first pass), n.z $227 and w.x $224 (later
// pass), 9 short. Still 15 bytes with fDot, fDist or d const or not and w by its constructor; w built from its three
// values is 8, member by member 19-42, `CVector w = vPedPos; w -= vv;` 154, a reference to the ped's position in the
// shelter branch 4.
// (opx, 2026-11-13) The commute log: n is $14/$16/$18 (x/y/z), w $24/$26/$21, vv $30/$27/$195, and the z product puts
// w.z ($21, rank 02a0) before n.z ($18, 0240). The original needs w.z below n.z with the sum still y, z, x (with ranks
// 32n, wy + 2ny > nz + 2wz > wx + 2nx), e.g. w.z 13-17. Of 2592 combinations of the shelter branch's local, the
// declarations, vPedPos (reference or copy), d, fDist, w and fDot forms, only `CVector w; w = vPedPos - vv;` with fDist
// through DotProduct sorts fDot as the original does, and it adds a frame slot (149 bytes). Android's text gets the three
// products right (w.z $16) but sums y, x, z. w filled member by member in each of the six store orders, with every d,
// fDist and fDot form (216), doesn't either: w is always numbered after n.
// (x87a, 2026-11-12) By #2054's rule (docs/symptoms/2026-11-12-1732-*) this pair can't come from reference order: n and
// w are both stack locals and n is always referenced first (ComputeEffectForwardDir), so w loads first in all three
// products, while the original loads n.z first in the z one. Also no change: brackets round n.z, w.z, both, or every n
// component (2-4 bytes), DotProduct(n, w) or (w, n), w built by its constructor or component by component with w.z
// first (13-15). Brackets don't move a stack local (only a member read through two pointers, see FightHitCar).
// (tiny6, 2026-11-12) No change: 0 to 63 declarations inserted just ahead of the function (moves only its own params'
// and locals' symbol numbers) all keep the 2 bytes, and the logging compiler lists only 2.0f (bucket 0) and 1 (bucket
// 1) as unused constant temporaries, whose spellings (2, 2.0, false, 0 for 0.0f, 1 for true) fold to the same; every
// combination of fDist's forms (current, Android's `DotProduct(n, vPedPos) - d`, `+ d`, `d +`), fDot's (written out,
// DotProduct(n, w), DotProduct(w, n)), an early `return false` on fDist, one `&&` for the two tests, `CVector n, vv;`
// and `CVector w; w = ...;` (192 compiled, none below 2); gen.py's generators and call brackets.
// 2 bytes: the last dot product's z term loads w.z and multiplies by n.z, where the original loads n.z first (fld
// [esp + 0xc]; fmul [esp + 0x18]), whichever way round it's written. Android's (d = DotProduct(n, vv), fDist =
// DotProduct(n, vPedPos) - d, fDot = DotProduct(n, w)) is 15 bytes off: the original negates d and adds it, and its
// second dot product sums x, z, y; the written-out sums here are the closest of the term orders and DotProduct forms
// tried (#454 has the same family)
// Also tried (#235, 2026-11-11): the call-argument parentheses search, parentheses round the dot product's terms, its
// terms in other orders, w through FromSubtract (with DotProduct either way round), w built from its three values, and
// 1 to 6 extra valued locals.
// Also tried (pass 2, 2026-11-11): every operand order of fDot's three products (cl normalises them), fDot through a
// reference to n or to w, w built component by component or declared at the top, fDist's forms (const or not, in
// the if, bracketed -DotProduct, DotProduct(vv, n)) and nr2's pg3 parentheses search: still 2 bytes.
// Also tried (p3a, 2026-11-12): the dot product written in the if (DotProduct either way round, bracketed),
// `ms_fInfluenceCosTheta < fDot`, fDot not const, a reference to w, w by `-=` or assigned after its declaration: no
// better.
// (na6, 2026-11-12) The original's fDot is w.y*n.y, n.z*w.z, w.x*n.x: the y and x products load w first and the z one
// n first. That is the valued-locals family (docs/symptoms/2026-11-09-1505), but no count reaches it: 0 to 40 `int
// zzN = 0;` probes at the top of the body give 2, 4, 6, 13 or 17 bytes, and 0 to 63 just before fDot repeat 2, 4, 8 and
// 15 with a period of 8. Android's plane form (`d + DotProduct(n, vPedPos)` or `DotProduct(n, vPedPos) + d`) keeps fDist
// right, but with DotProduct for fDot the fDist terms move (15 bytes), and 0 to 40 probes on that form give 4, 11 or
// 15. vPedPos declared ahead of n or of vv changes the frame (232 bytes or more). In a cut-down copy (scratch) DotProduct(n, w)
// with the plane form gives exactly the original's fDot at +7 to +9 valued locals, so the term order is the count's.
// (mclose, 2026-11-13) Masked diff: 2 instructions, the z product's load order only. Reference locals don't reach it
// either: 1 to 9 `const CVector &` to n just before fDot give 2, 6, 12 or 6 masked instructions, and Android's text
// (8) with the same references stays at 8 to 14.
bool CPedAttractorManager::IsApproachable(C2dEffect *pEffect, const CMatrix &mat, const int iSlot, CPed *pPed)
{
    if (pEffect->attr.q.m_type == QT_SHELTER)
    {
        CVector vAttractorPos;
        ComputeEffectPos(pEffect, mat, vAttractorPos);
        return CWorld::GetIsLineOfSightClear(pPed->GetPosition(), vAttractorPos, true, false, false, false, false,
                                             false, false);
    }

    CVector n;
    ComputeEffectForwardDir(pEffect, mat, n);
    CVector vv;
    ComputeEffectPos(pEffect, mat, vv);
    float d = -DotProduct(n, vv);
    const CVector &vPedPos = pPed->GetPosition();
    const float fDist = d + (n.x * vPedPos.x + n.y * vPedPos.y + n.z * vPedPos.z);
    if (fDist > 0.0f)
    {
        CVector w = vPedPos - vv;
        w.z = 0.0f;
        w.Normalise();
        const float fDot = n.x * w.x + n.y * w.y + n.z * w.z;
        // Android compares with 0.25f; this build reads the constant at the end of the file's own
        if (fDot > ms_fInfluenceCosTheta)
        {
            if (CPedGeometryAnalyser::IsWanderPathClear(vPedPos, vv, 2.0f, 0) ==
                CPedGeometryAnalyser::WANDER_PATH_CLEAR)
                return true;
        }
    }
    return false;
}
#endif

std::vector<CVector> CPedShelterAttractor::ms_displacements;

void CPedAttractorPedPlacer::PlacePedAtEffect(const C2dEffect &effect, CEntity *pEntity, CPed *pPed, float dist)
{
    CMatrix mat;
    // the other way round from Android's: the original's SetUnity comes first
    if (!pEntity)
        mat.SetUnity();
    else
        mat = pEntity->GetMatrix();

    CVector vAttractorPos;
    CPedAttractorManager::ComputeEffectPos(&effect, mat, vAttractorPos);
    CVector vUseDir;
    CPedAttractorManager::ComputeEffectUseDir(&effect, mat, vUseDir);
    CVector vForwardDir;
    CPedAttractorManager::ComputeEffectForwardDir(&effect, mat, vForwardDir);
    CVector vQueueDir;
    CPedAttractorManager::ComputeEffectQueueDir(&effect, mat, vQueueDir);

    CVector vScaledForwardDir = vForwardDir;
    vScaledForwardDir *= dist;
    CVector vUsePos;
    vUsePos.FromAdd(vScaledForwardDir, vAttractorPos);
    CPedPlacement::FindZCoorForPed(&vUsePos);
    pPed->SetPosition(vUsePos);

    float heading = CGeneral::GetRadianAngleBetweenPoints(vUseDir.x, vUseDir.y, 0.0f, 0.0f);
    heading = CGeneral::LimitRadianAngle(heading);
    pPed->SetDesiredHeading(heading);
    pPed->SetCurrentHeading(heading);
    pPed->SetHeading(heading);

    float fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(vUseDir.x, vUseDir.y, 0.0f, 0.0f);
    fDesiredHeading = CGeneral::LimitRadianAngle(fDesiredHeading);
    pPed->SetDesiredHeading(fDesiredHeading);
    pPed->SetCurrentHeading(fDesiredHeading);
}

void CPedAttractor::AbortPedTasks()
{
    int i;
    const int N = m_pedTaskPairs.size();
    for (i = 0; i < N; i++)
    {
        CPedTaskPair &r = m_pedTaskPairs[i];
        r.Flush();
    }
}

bool CPedAttractor::IsRegisteredWithPed(const CPed *pPed) const
{
    {
        int i;
        const int N = m_attractPeds.size();
        for (i = 0; i < N; i++)
        {
            // pPed first, where Android has it second: the original compares cmp edi, [esi]
            if (pPed == m_attractPeds[i])
                return true;
        }
    }
    {
        int i;
        const int N = m_arrivedPeds.size();
        for (i = 0; i < N; i++)
        {
            if (pPed == m_arrivedPeds[i])
                return true;
        }
    }
    return false;
}

bool CPedAttractor::IsAtHeadOfQueue(CPed *pPed) const
{
    return m_arrivedPeds[0] == pPed;
}

int CPedAttractor::GetQueueSlot(const CPed *pPed) const
{
    int iSlot = -1;
    int i;
    const int N = m_arrivedPeds.size();
    for (i = 0; i < N; i++)
    {
        CPed *p = m_arrivedPeds[i];
        if (p == pPed)
        {
            iSlot = i;
            break;
        }
    }
    return iSlot;
}

CPed *CPedAttractor::GetHeadOfQueue() const
{
    if (m_arrivedPeds.size() == 0)
        return NULL;
    return m_arrivedPeds[0];
}

CPed *CPedAttractor::GetTailOfQueue() const
{
    if (m_arrivedPeds.size() == 0)
        return NULL;
    return m_arrivedPeds[m_arrivedPeds.size() - 1];
}

bool CPedAttractorManager::RemoveEffect(const C2dEffect *pEffect, const std::vector<CPedAttractor *> &attractors) const
{
    const int N = attractors.size();
    for (int i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect)
            p->AbortPedTasks();
    }
    return false;
}

bool CPedAttractorManager::IsPedRegistered(CPed *pPed, const std::vector<CPedAttractor *> &attractors) const
{
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *pAtt = attractors[i];
        if (pAtt->IsRegisteredWithPed(pPed))
            return true;
    }
    return false;
}

bool CPedAttractorManager::IsPedRegisteredWithEffect(CPed *pPed, const C2dEffect *pEffect, const CEntity *pEntity,
                                                     const std::vector<CPedAttractor *> &attractors) const
{
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect && p->GetEntity() == pEntity && p->IsRegisteredWithPed(pPed))
            return true;
    }
    return false;
}

CPedAttractor *CPedAttractorManager::FindAssociatedAttractor(const C2dEffect *pEffect, const CEntity *pEntity,
                                                             const std::vector<CPedAttractor *> &attractors) const
{
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect && p->GetEntity() == pEntity)
            return p;
    }
    return NULL;
}

CPed *CPedAttractorManager::GetPedUsingEffect(const C2dEffect *pEffect, const CEntity *pEntity,
                                              const std::vector<CPedAttractor *> &attractors)
{
    const int N = attractors.size();
    for (int i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect && p->GetEntity() == pEntity)
            return p->GetHeadOfQueue();
    }
    return NULL;
}

const CPedAttractor *CPedAttractorManager::GetRelevantAttractor(const CPed *pPed, const C2dEffect *pEffect,
                                                                const CEntity *pEntity,
                                                                const std::vector<CPedAttractor *> &attractors) const
{
    const int N = attractors.size();
    for (int i = 0; i < N; i++)
    {
        const CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect && p->GetEntity() == pEntity && p->IsRegisteredWithPed(pPed))
            return p;
    }
    return NULL;
}

bool CPedAttractorManager::RemoveEffect(const C2dEffect *pEffect) const
{
    switch (pEffect->attr.q.m_type)
    {
    case QT_SEAT:
        return RemoveEffect(pEffect, m_seats);
    case QT_ATM:
        return RemoveEffect(pEffect, m_atms);
    case QT_BUS_STOP:
        return RemoveEffect(pEffect, m_stops);
    case QT_PIZZA:
        return RemoveEffect(pEffect, m_pizzas);
    case QT_SHELTER:
        return RemoveEffect(pEffect, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return RemoveEffect(pEffect, m_triggerScripts);
    case QT_LOOK_AT:
        return RemoveEffect(pEffect, m_lookAts);
    case QT_SCRIPTED:
        return RemoveEffect(pEffect, m_scripted);
    case QT_PARK:
        return RemoveEffect(pEffect, m_parks);
    case QT_STEP:
        return RemoveEffect(pEffect, m_steps);
    }
    return false;
}

bool CPedAttractorManager::HasEmptySlot(const C2dEffect *pEffect, const CEntity *pEntity)
{
    if (!pEffect)
        return false;

    if (pEffect->m_type != ET_PEDQUEUE)
        return false;

    CPedAttractor *pAttractor = NULL;
    switch (pEffect->attr.q.m_type)
    {
    case QT_ATM:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_atms);
        break;
    case QT_SEAT:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_seats);
        break;
    case QT_BUS_STOP:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_stops);
        break;
    case QT_PIZZA:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_pizzas);
        break;
    case QT_SHELTER:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_shelters);
        break;
    case QT_TRIGGER_SCRIPT:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_triggerScripts);
        break;
    case QT_LOOK_AT:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_lookAts);
        break;
    case QT_SCRIPTED:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_scripted);
        break;
    case QT_PARK:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_parks);
        break;
    case QT_STEP:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_steps);
        break;
    }

    // Android returns HasEmptySlot's result first; the original's block for no attractor comes first
    if (!pAttractor)
        return true;
    return pAttractor->HasEmptySlot();
}

bool CPedAttractorManager::HasQueueTailArrivedAtSlot(const C2dEffect *pEffect, const CEntity *pEntity)
{
    if (!pEffect)
        return false;

    if (pEffect->m_type != ET_PEDQUEUE)
        return false;

    CPedAttractor *pAttractor = NULL;
    switch (pEffect->attr.q.m_type)
    {
    case QT_ATM:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_atms);
        break;
    case QT_SEAT:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_seats);
        break;
    case QT_BUS_STOP:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_stops);
        break;
    case QT_PIZZA:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_pizzas);
        break;
    case QT_SHELTER:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_shelters);
        break;
    case QT_TRIGGER_SCRIPT:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_triggerScripts);
        break;
    case QT_LOOK_AT:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_lookAts);
        break;
    case QT_SCRIPTED:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_scripted);
        break;
    case QT_PARK:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_parks);
        break;
    case QT_STEP:
        pAttractor = FindAssociatedAttractor(pEffect, pEntity, m_steps);
        break;
    }

    if (!pAttractor)
        return true;

    const int iTargetSlot = pAttractor->ComputeFreeSlot() - 1;
    const CPed *pTail = pAttractor->GetTailOfQueue();
    if (!pTail)
        return true;

    // ? true : false and &&, where Android has != NULL and an if: the original's are test/setne, and 1 or 0 in eax
    if (pTail == pAttractor->GetHeadOfQueue())
        return pTail->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_USE_ATTRACTOR) ? true : false;

    CTaskComplexWaitAtAttractor *pTask =
        (CTaskComplexWaitAtAttractor *)pTail->GetPedIntelligence()->FindTaskActiveByType(
            CTaskTypes::TASK_COMPLEX_WAIT_AT_ATTRACTOR);
    return pTask && pTask->GetQueueSlot() == iTargetSlot;
}

bool CPedAttractorManager::IsPedRegisteredWithEffect(CPed *pPed) const
{
    if (IsPedRegistered(pPed, m_seats))
        return true;
    if (IsPedRegistered(pPed, m_atms))
        return true;
    if (IsPedRegistered(pPed, m_stops))
        return true;
    if (IsPedRegistered(pPed, m_pizzas))
        return true;
    if (IsPedRegistered(pPed, m_shelters))
        return true;
    if (IsPedRegistered(pPed, m_triggerScripts))
        return true;
    if (IsPedRegistered(pPed, m_lookAts))
        return true;
    if (IsPedRegistered(pPed, m_scripted))
        return true;
    if (IsPedRegistered(pPed, m_parks))
        return true;
    if (IsPedRegistered(pPed, m_steps))
        return true;
    return false;
}

bool CPedAttractorManager::IsPedRegisteredWithEffect(CPed *pPed, const C2dEffect *pEffect, const CEntity *pEntity) const
{
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_seats))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_atms))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_stops))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_pizzas))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_shelters))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_triggerScripts))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_lookAts))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_scripted))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_parks))
        return true;
    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity, m_steps))
        return true;
    return false;
}

CPed *CPedAttractorManager::GetPedUsingEffect(const C2dEffect *pEffect, const CEntity *pEntity)
{
    switch (pEffect->attr.q.m_type)
    {
    case QT_ATM:
        return GetPedUsingEffect(pEffect, pEntity, m_atms);
    case QT_SEAT:
        return GetPedUsingEffect(pEffect, pEntity, m_seats);
    case QT_BUS_STOP:
        return GetPedUsingEffect(pEffect, pEntity, m_stops);
    case QT_PIZZA:
        return GetPedUsingEffect(pEffect, pEntity, m_pizzas);
    case QT_SHELTER:
        return GetPedUsingEffect(pEffect, pEntity, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return GetPedUsingEffect(pEffect, pEntity, m_triggerScripts);
    case QT_LOOK_AT:
        return GetPedUsingEffect(pEffect, pEntity, m_lookAts);
    case QT_SCRIPTED:
        return GetPedUsingEffect(pEffect, pEntity, m_scripted);
    case QT_PARK:
        return GetPedUsingEffect(pEffect, pEntity, m_parks);
    case QT_STEP:
        return GetPedUsingEffect(pEffect, pEntity, m_steps);
    }
    return NULL;
}

const CPedAttractor *CPedAttractorManager::GetRelevantAttractor(const CPed *pPed, const C2dEffect *pEffect,
                                                                const CEntity *pEntity) const
{
    const CPedAttractor *p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_atms);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_seats);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_stops);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_pizzas);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_shelters);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_triggerScripts);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_lookAts);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_scripted);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_parks);
    if (p)
        return p;

    p = GetRelevantAttractor(pPed, pEffect, pEntity, m_steps);
    if (p)
        return p;

    return NULL;
}

CTask *CPedAttractor::GetTaskForPed(CPed *pPed) const
{
    CTask *pReturnTask = NULL;
    int i;
    const int N = m_pedTaskPairs.size();
    for (i = 0; i < N; i++)
    {
        const CPedTaskPair &pedTaskPair = m_pedTaskPairs[i];
        if (pedTaskPair.m_pPed == pPed)
        {
            pReturnTask = pedTaskPair.m_pTask;
            if (!pedTaskPair.m_bUsedTask)
            {
                for (std::vector<const CTask *>::iterator it = ms_tasks.begin(); it != ms_tasks.end(); it++)
                {
                    if (*it == pReturnTask)
                    {
                        ms_tasks.erase(it);
                        break;
                    }
                }
            }
            ((CPedTaskPair &)pedTaskPair).m_bUsedTask = true;
            break;
        }
    }
    return pReturnTask;
}

bool CPedAttractor::DeRegisterPed(CPed *pPed)
{
    std::vector<CPedTaskPair>::iterator it2 = m_pedTaskPairs.begin();
    while (it2 != m_pedTaskPairs.end())
    {
        const CPedTaskPair &r = *it2;
        if (r.m_pPed == pPed)
        {
            m_pedTaskPairs.erase(it2);
            break;
        }
        it2++;
    }

    for (std::vector<CPed *>::iterator it = m_attractPeds.begin(); it != m_attractPeds.end(); it++)
    {
        CPed *p = *it;
        if (p == pPed)
        {
            m_attractPeds.erase(it);
            return true;
        }
    }

    return BroadcastDeparture(pPed);
}

bool CPedAttractorManager::BroadcastDeparture(CPed *pPed, CPedAttractor *pInputAttractor,
                                              std::vector<CPedAttractor *> &attractors)
{
    if (!pInputAttractor)
        return false;

    CPedAttractor *pAttractor = NULL;
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p == pInputAttractor)
        {
            pAttractor = p;
            break;
        }
    }

    if (!pAttractor)
        return false;

    pAttractor->BroadcastDeparture(pPed);

    if (pAttractor->GetNoOfRegisteredPeds() == 0)
    {
        for (std::vector<CPedAttractor *>::iterator it = attractors.begin(); it != attractors.end(); it++)
        {
            CPedAttractor *p = *it;
            if (p == pAttractor)
            {
                attractors.erase(it);
                break;
            }
        }
        delete pAttractor;
    }
    return true;
}

bool CPedAttractorManager::DeRegisterPed(CPed *pPed, CPedAttractor *pInputAttractor,
                                         std::vector<CPedAttractor *> &attractors)
{
    if (!pInputAttractor)
        return false;

    CPedAttractor *pAttractor = NULL;
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p == pInputAttractor)
        {
            pAttractor = p;
            break;
        }
    }

    if (!pAttractor)
        return false;

    pAttractor->DeRegisterPed(pPed);

    if (pAttractor->GetNoOfRegisteredPeds() == 0)
    {
        for (std::vector<CPedAttractor *>::iterator it = attractors.begin(); it != attractors.end(); it++)
        {
            CPedAttractor *p = *it;
            if (p == pAttractor)
            {
                attractors.erase(it);
                break;
            }
        }
        delete pAttractor;
    }
    return true;
}

bool CPedAttractorManager::DeRegisterPed(CPed *pPed, CPedAttractor *pAttractor)
{
    if (!pAttractor)
        return false;

    if (!IsPedRegisteredWithEffect(pPed))
        return false;

    switch (pAttractor->GetType())
    {
    case QT_SEAT:
        return DeRegisterPed(pPed, pAttractor, m_seats);
    case QT_ATM:
        return DeRegisterPed(pPed, pAttractor, m_atms);
    case QT_BUS_STOP:
        return DeRegisterPed(pPed, pAttractor, m_stops);
    case QT_PIZZA:
        return DeRegisterPed(pPed, pAttractor, m_pizzas);
    case QT_SHELTER:
        return DeRegisterPed(pPed, pAttractor, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return DeRegisterPed(pPed, pAttractor, m_triggerScripts);
    case QT_LOOK_AT:
        return DeRegisterPed(pPed, pAttractor, m_lookAts);
    case QT_SCRIPTED:
        return DeRegisterPed(pPed, pAttractor, m_scripted);
    case QT_PARK:
        return DeRegisterPed(pPed, pAttractor, m_parks);
    case QT_STEP:
        return DeRegisterPed(pPed, pAttractor, m_steps);
    }
    return false;
}

bool CPedAttractorManager::BroadcastDeparture(CPed *pPed, CPedAttractor *pAttractor)
{
    if (!pAttractor)
        return false;

    if (!IsPedRegisteredWithEffect(pPed))
        return false;

    switch (pAttractor->GetType())
    {
    case QT_SEAT:
        return BroadcastDeparture(pPed, pAttractor, m_seats);
    case QT_ATM:
        return BroadcastDeparture(pPed, pAttractor, m_atms);
    case QT_BUS_STOP:
        return BroadcastDeparture(pPed, pAttractor, m_stops);
    case QT_PIZZA:
        return BroadcastDeparture(pPed, pAttractor, m_pizzas);
    case QT_SHELTER:
        return BroadcastDeparture(pPed, pAttractor, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return BroadcastDeparture(pPed, pAttractor, m_triggerScripts);
    case QT_LOOK_AT:
        return BroadcastDeparture(pPed, pAttractor, m_lookAts);
    case QT_SCRIPTED:
        return BroadcastDeparture(pPed, pAttractor, m_scripted);
    case QT_PARK:
        return BroadcastDeparture(pPed, pAttractor, m_parks);
    case QT_STEP:
        return BroadcastDeparture(pPed, pAttractor, m_steps);
    }
    return false;
}

CPedAttractor::CPedAttractor(C2dEffect *pEffect, CEntity *pEntity, const int iMoveState, const int iMaxNoOfPeds,
                             const float fSpacing, const float fAchieveQueueTime, const float fAchieveQueueShuffleTime,
                             const float fArriveRange, const float fHeadingRange, const float fDeltaPos,
                             const float fDeltaHeading)
    : m_pEffect(pEffect),
      m_pEntity(pEntity),
      m_iMaxNoOfPeds(iMaxNoOfPeds),
      m_fSpacing(fSpacing),
      m_fAchieveQueueTime(fAchieveQueueTime),
      m_fAchieveQueueShuffleTime(fAchieveQueueShuffleTime),
      m_fArriveRange(fArriveRange),
      m_fHeadingRange(fHeadingRange),
      m_fDeltaPos(fDeltaPos),
      m_fDeltaHeading(fDeltaHeading),
      m_iMoveState(iMoveState)
{
    if (m_pEntity)
        m_pEntity->RegisterReference(&m_pEntity);

    {
        CMatrix m;
        if (m_pEntity)
            m = m_pEntity->GetMatrix();
        else
            m.SetScale(1.0f);
        CPedAttractorManager::ComputeEffectPos(pEffect, m, m_vPos);
        CPedAttractorManager::ComputeEffectQueueDir(pEffect, m, m_vQueueDir);
        CPedAttractorManager::ComputeEffectUseDir(pEffect, m, m_vUseDir);

        sprintf(m_scriptName, m_pEffect->attr.q.m_scriptName);
    }
}

void CPedAttractor::SetTaskForPed(CPed *pPed, CTask *pTask)
{
    int i;
    const int N = m_pedTaskPairs.size();
    for (i = 0; i < N; i++)
    {
        CPedTaskPair &pedTaskPair = m_pedTaskPairs[i];
        if (pedTaskPair.m_pPed == pPed)
        {
            if (!pedTaskPair.m_bUsedTask && pedTaskPair.m_pTask)
            {
                std::vector<const CTask *>::iterator it = ms_tasks.begin();
                while (it != ms_tasks.end())
                {
                    if (*it == pedTaskPair.m_pTask)
                    {
                        ms_tasks.erase(it);
                        break;
                    }
                    it++;
                }
                delete pedTaskPair.m_pTask;
            }
            pedTaskPair.m_pTask = pTask;
            pedTaskPair.m_bUsedTask = false;
            ms_tasks.push_back(pedTaskPair.m_pTask);
            return;
        }
    }

    CPedTaskPair pedTaskPair(pPed, pTask, -1);
    m_pedTaskPairs.push_back(pedTaskPair);
    ms_tasks.push_back(pedTaskPair.m_pTask);
}

bool CPedAttractor::RegisterPed(CPed *pPed)
{
    for (std::vector<CPed *>::iterator it = m_attractPeds.begin(); it != m_attractPeds.end(); it++)
    {
        if (*it == pPed)
        {
            m_attractPeds.erase(it);
            return false;
        }
    }

    if (GetNoOfRegisteredPeds() >= m_iMaxNoOfPeds)
        return false;

    {
        m_attractPeds.push_back(pPed);
        const int iSlot = ComputeFreeSlot();
        CVector vAttractPos;
        ComputeAttractPos(iSlot, vAttractPos);
        float fAttractHeading;
        ComputeAttractHeading(iSlot, fAttractHeading);
        float fAttractTime;
        ComputeAttractTime(iSlot, false, fAttractTime);
        SetTaskForPed(
            pPed, new CTaskComplexGoToAttractor(this, vAttractPos, fAttractHeading, fAttractTime, iSlot, m_iMoveState));
    }
    return true;
}

bool CPedAttractor::BroadcastArrival(CPed *pPed)
{
    bool bHasAlreadyArrived = false;
    std::vector<CPed *>::iterator it = m_arrivedPeds.begin();
    while (it != m_arrivedPeds.end())
    {
        CPed *p = *it;
        if (p == pPed)
        {
            bHasAlreadyArrived = true;
            break;
        }
        it++;
    }

    if (!bHasAlreadyArrived)
    {
        m_arrivedPeds.push_back(pPed);

        it = m_attractPeds.begin();
        while (it != m_attractPeds.end())
        {
            CPed *p = *it;
            if (p == pPed)
            {
                it = m_attractPeds.erase(it);
                break;
            }
            it++;
        }

        it = m_attractPeds.begin();
        while (it != m_attractPeds.end())
        {
            CPed *p = *it;
            it++;
            const int iSlot = ComputeFreeSlot();
            CVector vPos;
            ComputeAttractPos(iSlot, vPos);
            float fHeading;
            ComputeAttractHeading(iSlot, fHeading);
            float fTime;
            ComputeAttractTime(iSlot, false, fTime);
            SetTaskForPed(p, new CTaskComplexGoToAttractor(this, vPos, fHeading, fTime, iSlot, 4));
        }
    }

    if (IsAtHeadOfQueue(pPed))
    {
        if (GetType() == QT_SCRIPTED)
            SetTaskForPed(pPed, new CTaskComplexUsePairedAttractor(this));
        else
            SetTaskForPed(pPed, new CTaskComplexUseAttractor(this));
    }
    else
        SetTaskForPed(pPed, new CTaskComplexWaitAtAttractor(this, GetQueueSlot(pPed)));

    return true;
}

bool CPedAttractor::BroadcastDeparture(CPed *pLeavingPed)
{
    int iFreeSlot = -1;
    int i;
    const int N = m_arrivedPeds.size();
    for (i = 0; i < N; i++)
    {
        CPed *pArrivedPed = m_arrivedPeds[i];
        if (pArrivedPed == pLeavingPed)
        {
            iFreeSlot = i;
            break;
        }
    }

    if (iFreeSlot < 0)
        return false;

    for (i = iFreeSlot + 1; i < N; i++)
    {
        CPed *pArrivedPed = m_arrivedPeds[i];
        const int iSlot = i - 1;
        CVector vAttractPos;
        ComputeAttractPos(iSlot, vAttractPos);
        float fAttractHeading;
        ComputeAttractHeading(iSlot, fAttractHeading);
        float fTime;
        ComputeAttractTime(iSlot, true, fTime);
        CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence;
        pTaskSeq->AddTask(new CTaskSimpleStandStill(2000 * i, false, false, 8.0f));
        pTaskSeq->AddTask(new CTaskComplexGoToAttractor(this, vAttractPos, fAttractHeading, fTime, iSlot, 4));
        SetTaskForPed(pArrivedPed, pTaskSeq);
    }

    for (std::vector<CPedTaskPair>::iterator it = m_pedTaskPairs.begin(); it != m_pedTaskPairs.end(); it++)
    {
        const CPedTaskPair &r = *it;
        if (r.m_pPed == pLeavingPed)
        {
            m_pedTaskPairs.erase(it);
            break;
        }
    }

    m_arrivedPeds.erase(m_arrivedPeds.begin() + iFreeSlot);

    {
        int i;
        const int N = m_attractPeds.size();
        for (i = 0; i < N; i++)
        {
            CPed *pAttractPed = m_attractPeds[i];
            const int iSlot = ComputeFreeSlot();
            CVector vPos;
            ComputeAttractPos(iSlot, vPos);
            float fHeading;
            ComputeAttractHeading(iSlot, fHeading);
            float fTime;
            ComputeAttractTime(iSlot, false, fTime);
            SetTaskForPed(pAttractPed, new CTaskComplexGoToAttractor(this, vPos, fHeading, fTime, iSlot, 4));
        }
    }

    return true;
}

const CVector &CPedShelterAttractor::GetDisplacement(const int iSlot)
{
    if (ms_displacements.size() == 0)
    {
        for (int i = 0; i < 5; i++)
        {
            bool bDegeneratePoint = true;
            CVector v;
            while (bDegeneratePoint)
            {
                bDegeneratePoint = false;
                const float fTheta = CGeneral::GetRandomNumberInRange(0.0f, TWOPI);
                const float fCosTheta = CMaths::Cos(fTheta);
                const float fSinTheta = CMaths::Sin(fTheta);
                const float fRadius = CGeneral::GetRandomNumberInRange(0.0f, 2.0f);
                v = CVector(fCosTheta * fRadius, fSinTheta * fRadius, 0.0f);
                int j;
                const int N = ms_displacements.size();
                for (j = 0; j < N; j++)
                {
                    if ((ms_displacements[j] - v).MagnitudeSqr() < 1.0f)
                    {
                        bDegeneratePoint = true;
                        j = N;
                    }
                }
            }
            ms_displacements.push_back(v);
        }
    }
    return ms_displacements[iSlot];
}

bool CPedShelterAttractor::BroadcastDeparture(CPed *pLeavingPed)
{
    int iFreeSlot = -1;
    int i;
    const int N = m_arrivedPeds.size();
    for (i = 0; i < N; i++)
    {
        CPed *pArrivedPed = m_arrivedPeds[i];
        if (pArrivedPed == pLeavingPed)
        {
            iFreeSlot = i;
            break;
        }
    }

    if (iFreeSlot < 0)
        return false;

    for (std::vector<CPedTaskPair>::iterator it = m_pedTaskPairs.begin(); it != m_pedTaskPairs.end(); it++)
    {
        const CPedTaskPair &r = *it;
        if (r.m_pPed == pLeavingPed)
        {
            m_pedTaskPairs.erase(it);
            break;
        }
    }

    m_arrivedPeds.erase(m_arrivedPeds.begin() + iFreeSlot);

    {
        const int N = m_attractPeds.size();
        for (int i = 0; i < N; i++)
        {
            CPed *pAttractPed = m_attractPeds[i];
            const int iSlot = m_arrivedPeds.size();
            CVector vPos;
            ComputeAttractPos(iSlot, vPos);
            float fHeading;
            ComputeAttractHeading(iSlot, fHeading);
            float fTime = m_fAchieveQueueTime;
            CTask *pTask = new CTaskComplexGoToAttractor(this, vPos, fHeading, fTime, iSlot, 4);
            SetTaskForPed(pAttractPed, pTask);
        }
    }
    return true;
}

void CPedShelterAttractor::ComputeAttractPos(const int iSlot, CVector &vAttractPos) const
{
    if (m_pEffect)
    {
        const CVector &vPos = m_vPos;
        const CVector &vDelta = GetDisplacement(iSlot);
        vAttractPos = vPos + vDelta;
    }
}

const int CPedShelterAttractor::ms_iMaxSlots = 5;

const int CPedAtmAttractor::ms_iMaxSlots = 5;
const float CPedAtmAttractor::ms_fSpacing = 1.0f;
const float CPedAtmAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedAtmAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedAtmAttractor::ms_fArriveRange = 0.2f;
const float CPedAtmAttractor::ms_fHeadingRange = 0.15f;
const float CPedAtmAttractor::ms_fDeltaPos = 0.1f;
const float CPedAtmAttractor::ms_fDeltaHeading = 0.1f;

const int CPedSeatAttractor::ms_iMaxSlots = 1;
const float CPedSeatAttractor::ms_fSpacing = 1.0f;
const float CPedSeatAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedSeatAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedSeatAttractor::ms_fArriveRange = 0.125f;
const float CPedSeatAttractor::ms_fHeadingRange = 0.1f;
const float CPedSeatAttractor::ms_fDeltaPos = 0.1f;
const float CPedSeatAttractor::ms_fDeltaHeading = 0.1f;

const int CPedStopAttractor::ms_iMaxSlots = 5;
const float CPedStopAttractor::ms_fSpacing = 1.0f;
const float CPedStopAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedStopAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedStopAttractor::ms_fArriveRange = 0.2f;
const float CPedStopAttractor::ms_fHeadingRange = 0.1f;
const float CPedStopAttractor::ms_fDeltaPos = 0.1f;
const float CPedStopAttractor::ms_fDeltaHeading = 0.1f;

const int CPedPizzaAttractor::ms_iMaxSlots = 5;
const float CPedPizzaAttractor::ms_fSpacing = 1.0f;
const float CPedPizzaAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedPizzaAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedPizzaAttractor::ms_fArriveRange = 0.2f;
const float CPedPizzaAttractor::ms_fHeadingRange = 0.1f;
const float CPedPizzaAttractor::ms_fDeltaPos = 0.1f;
const float CPedPizzaAttractor::ms_fDeltaHeading = 0.1f;
const float CPedPizzaAttractor::ms_fPizzaOrderTime = 2000.0f;

const float CPedShelterAttractor::ms_fSpacing = 1.0f;
const float CPedShelterAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedShelterAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedShelterAttractor::ms_fArriveRange = 0.5f;
const float CPedShelterAttractor::ms_fHeadingRange = 6.28f;
const float CPedShelterAttractor::ms_fDeltaPos = 0.1f;
const float CPedShelterAttractor::ms_fDeltaHeading = 0.1f;

const int CPedTriggerScriptAttractor::ms_iMaxSlots = 1;
const float CPedTriggerScriptAttractor::ms_fSpacing = 1.0f;
const float CPedTriggerScriptAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedTriggerScriptAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedTriggerScriptAttractor::ms_fArriveRange = 0.125f;
const float CPedTriggerScriptAttractor::ms_fHeadingRange = 0.1f;
const float CPedTriggerScriptAttractor::ms_fDeltaPos = 0.1f;
const float CPedTriggerScriptAttractor::ms_fDeltaHeading = 0.1f;

const int CPedLookAtAttractor::ms_iMaxSlots = 1;
const float CPedLookAtAttractor::ms_fSpacing = 1.0f;
const float CPedLookAtAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedLookAtAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedLookAtAttractor::ms_fArriveRange = 0.125f;
const float CPedLookAtAttractor::ms_fHeadingRange = 0.1f;
const float CPedLookAtAttractor::ms_fDeltaPos = 0.1f;
const float CPedLookAtAttractor::ms_fDeltaHeading = 0.1f;

const int CPedScriptedAttractor::ms_iMaxSlots = 1;
const float CPedScriptedAttractor::ms_fSpacing = 1.0f;
const float CPedScriptedAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedScriptedAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedScriptedAttractor::ms_fArriveRange = 0.125f;
const float CPedScriptedAttractor::ms_fHeadingRange = 0.1f;
const float CPedScriptedAttractor::ms_fDeltaPos = 0.1f;
const float CPedScriptedAttractor::ms_fDeltaHeading = 0.1f;

const int CPedParkAttractor::ms_iMaxSlots = 1;
const float CPedParkAttractor::ms_fSpacing = 1.0f;
const float CPedParkAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedParkAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedParkAttractor::ms_fArriveRange = 0.125f;
const float CPedParkAttractor::ms_fHeadingRange = 0.1f;
const float CPedParkAttractor::ms_fDeltaPos = 0.1f;
const float CPedParkAttractor::ms_fDeltaHeading = 0.1f;

const int CPedStepAttractor::ms_iMaxSlots = 1;
const float CPedStepAttractor::ms_fSpacing = 1.0f;
const float CPedStepAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedStepAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedStepAttractor::ms_fArriveRange = 0.125f;
const float CPedStepAttractor::ms_fHeadingRange = 0.1f;
const float CPedStepAttractor::ms_fDeltaPos = 0.1f;
const float CPedStepAttractor::ms_fDeltaHeading = 0.1f;

const float CPedAttractorManager::ms_fSearchDistance = 15.0f;
const float CPedAttractorManager::ms_fInfluenceDistance = 10.0f;
// here, where Android has it second: IsApproachable's 0.25 is the one after ms_fInfluenceDistance (86c534)
const float CPedAttractorManager::ms_fInfluenceCosTheta = 0.25f;

CPedAttractorManager *GetPedAttractorManager()
{
    static CPedAttractorManager *p = NULL;
    if (p == NULL)
    {
        p = new CPedAttractorManager;
    }
    return p;
}

// (ch22, 2026-11-13) sub_4cc5c0's lever (a test on an expression isn't threaded where one on a local is,
// docs/symptoms/2026-11-13-1403) doesn't reach a select: `if (PedAttractorPool.GetSlot(i))` with the pointer assigned
// inside the if (145 bytes), with no pointer local at all (710) or assigned ahead and GetSlot(i) tested again (226)
// all still jump from the flag test to the loop's end. The original also stores the pointer to its slot between
// `cmp ecx, esi` and the `je`, on both paths, where cl stores it after the test, on the path that uses it.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: optimiser threading (blocks log): `retarget
// known jmp@1306 L64765@1307 -> L41979@1304` sends GetSlot's NULL straight to the loop's end; the original works it out
// (jns / xor ecx / jmp) and tests it.
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: nothing closer.
// (gp3c batch, ~65 variants) `continue` on a NULL slot, `== NULL`, the type in a local, the pool through a pointer, the
// slot pointer declared in the loop, a count-down or forward for loop (up to 3 at once) and generators
// (sink/hoist/tail/swap/lone/probe): GetSlot's NULL is still jump-threaded (5 normalised, as here)
// Draft, but outside #ifdef NONMATCHING: the matching build compiles it for CPool<CPedAttractor>::GetSlot's
// out-of-line copy (5e9d70), which only it emits. Its own asm stays linked.
// the original works out GetSlot's NULL into ecx (jns / xor ecx, ecx / jmp) and then tests it (cmp ecx, esi) before the
// switch, where cl jumps from the flag test straight to the loop's end and tests the pointer with add's flags; tried the
// pointer declared in the loop. CEntryExitManager::Shutdown's original has cl's form, so something else here keeps it
// (2026-11-11: `!= NULL`, the pointer initialised to NULL, the test as an assignment, `while (i) { i--; ...`, a for loop
// counting down and GetPedAttractorPool() at each use changed nothing or were worse). QT_SEAT's case ahead of QT_ATM's
// gives the original's order of the case bodies (nearmiss3).
void CPedAttractorManager::RestoreStuffFromMem()
{
    m_seats.clear();
    m_atms.clear();
    m_stops.clear();
    m_pizzas.clear();
    m_shelters.clear();
    m_triggerScripts.clear();
    m_lookAts.clear();
    m_scripted.clear();
    m_parks.clear();
    m_steps.clear();

    CPedAttractorPool &PedAttractorPool = CPools::GetPedAttractorPool();
    CPedAttractor *pPedAttractor;
    int i = PedAttractorPool.GetSize();
    while (i--)
    {
        pPedAttractor = PedAttractorPool.GetSlot(i);
        if (pPedAttractor)
        {
            switch (pPedAttractor->GetType())
            {
            case QT_SEAT:
                m_seats.push_back(pPedAttractor);
                break;
            case QT_ATM:
                m_atms.push_back(pPedAttractor);
                break;
            case QT_BUS_STOP:
                m_stops.push_back(pPedAttractor);
                break;
            case QT_PIZZA:
                m_pizzas.push_back(pPedAttractor);
                break;
            case QT_SHELTER:
                m_shelters.push_back(pPedAttractor);
                break;
            case QT_TRIGGER_SCRIPT:
                m_triggerScripts.push_back(pPedAttractor);
                break;
            case QT_LOOK_AT:
                m_lookAts.push_back(pPedAttractor);
                break;
            case QT_SCRIPTED:
                m_scripted.push_back(pPedAttractor);
                break;
            case QT_PARK:
                m_parks.push_back(pPedAttractor);
                break;
            case QT_STEP:
                m_steps.push_back(pPedAttractor);
                break;
            }
        }
    }
}

CPedAttractor *CPedAttractorManager::RegisterPed(CPed *pPed, C2dEffect *pEffect, CEntity *pEntity, const int iMoveState,
                                                 std::vector<CPedAttractor *> &attractors)
{
    CPedAttractor *pAttractor = NULL;
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect && p->GetEntity() == pEntity)
        {
            pAttractor = p;
            break;
        }
    }

    if (pAttractor == NULL)
    {
        switch (pEffect->attr.q.m_type)
        {
        case QT_ATM:
            pAttractor = new CPedAtmAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_SEAT:
            pAttractor = new CPedSeatAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_BUS_STOP:
            pAttractor = new CPedStopAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_PIZZA:
            pAttractor = new CPedPizzaAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_SHELTER:
            pAttractor = new CPedShelterAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_TRIGGER_SCRIPT:
            pAttractor = new CPedTriggerScriptAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_LOOK_AT:
            pAttractor = new CPedLookAtAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_SCRIPTED:
            pAttractor = new CPedScriptedAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_PARK:
            pAttractor = new CPedParkAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_STEP:
            pAttractor = new CPedStepAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        default:
            break;
        }
    }

    if (pAttractor)
        pAttractor->RegisterPed(pPed);

    return pAttractor;
}

CPedAttractor *CPedAttractorManager::RegisterPedWithAttractor(CPed *pPed, C2dEffect *pEffect, CEntity *pEntity,
                                                              const int iMoveState)
{
    if (CScripted2dEffects::GetIndex(pEffect) < 0 && !CEventAttractor::IsEffectActive(pEntity, pEffect))
        return NULL;

    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity))
        return NULL;

    if (pEffect->m_type != ET_PEDQUEUE)
        return NULL;

    switch (pEffect->attr.q.m_type)
    {
    case QT_SEAT:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_seats);
    case QT_ATM:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_atms);
    case QT_BUS_STOP:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_stops);
    case QT_PIZZA:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_pizzas);
    case QT_SHELTER:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_triggerScripts);
    case QT_LOOK_AT:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_lookAts);
    case QT_SCRIPTED:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_scripted);
    case QT_PARK:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_parks);
    case QT_STEP:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_steps);
    }
    return NULL;
}

bool CPedAttractorManager::BroadcastArrival(CPed *pPed, CPedAttractor *pAttractor)
{
    if (!pAttractor)
        return false;

    // Android's tests != true (cmp al, 1); this build tests it as a bool
    if (!IsPedRegisteredWithEffect(pPed))
        return false;

    switch (pAttractor->GetType())
    {
    case QT_SEAT:
        return BroadcastArrival(pPed, pAttractor, m_seats);
    case QT_ATM:
        return BroadcastArrival(pPed, pAttractor, m_atms);
    case QT_BUS_STOP:
        return BroadcastArrival(pPed, pAttractor, m_stops);
    case QT_PIZZA:
        return BroadcastArrival(pPed, pAttractor, m_pizzas);
    case QT_SHELTER:
        return BroadcastArrival(pPed, pAttractor, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return BroadcastArrival(pPed, pAttractor, m_triggerScripts);
    case QT_LOOK_AT:
        return BroadcastArrival(pPed, pAttractor, m_lookAts);
    case QT_SCRIPTED:
        return BroadcastArrival(pPed, pAttractor, m_scripted);
    case QT_PARK:
        return BroadcastArrival(pPed, pAttractor, m_parks);
    case QT_STEP:
        return BroadcastArrival(pPed, pAttractor, m_steps);
    }
    return false;
}

bool CPedAttractorManager::BroadcastArrival(CPed *pPed, CPedAttractor *pInputAttractor,
                                            std::vector<CPedAttractor *> &attractors)
{
    if (!pInputAttractor)
        return false;

    CPedAttractor *pAttractor = NULL;
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p == pInputAttractor)
        {
            pAttractor = p;
            break;
        }
    }

    if (!pAttractor)
        return false;

    // Android returns true after the call; here the attractor's result is returned
    return pAttractor->BroadcastArrival(pPed);
}
