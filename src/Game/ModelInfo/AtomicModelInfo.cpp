#include "AtomicModelInfo.h"
#include "ModelInfo.h"
#include "TimeModelInfo.h"
#include "../Animation/AnimManager.h"
#include "../Control/tag.h"
#include "../Core/KeyGen.h"
#include "../Pipes/CarFXRenderer.h"
#include "../Pipes/CustomBuildingRenderer.h"
#include "../Renderer/2DEffect.h"
#include <string.h>
#ifdef NONMATCHING
// for SetupVehicleUpgradeFlags, a draft
#include "VehicleModelInfo.h"
#include "../Renderer/HierarchyIds.h"
#endif

bool CDamageAtomicModelInfo::m_bCreateDamagedVersion;

inline bool CBaseModelInfo::IsVisibleFromDistance(float dist)
{
    return m_lodDistance * TheCamera.LODDistMultiplier > dist;
}

void CAtomicModelInfo::SetAtomic(RpAtomic *pAtomic)
{
    RpGeometry *pGeom;

    if (m_pRwObject)
    {
        pGeom = RpAtomicGetGeometry((RpAtomic *)m_pRwObject);

        m_num2dEffects -= RpGeometryGetNum2dEffects(pGeom);
    }

    m_pRwObject = (RwObject *)pAtomic;

    pGeom = RpAtomicGetGeometry(pAtomic);

    m_num2dEffects += RpGeometryGetNum2dEffects(pGeom);

    AddTexDictionaryRef();
    if (GetAnimFileIndex() != -1)
        CAnimManager::AddAnimBlockRef(GetAnimFileIndex());

    if (CCustomBuildingRenderer::IsCBPCPipelineAttached(pAtomic))
    {
        CCustomBuildingRenderer::AtomicSetup(pAtomic);
    }
    else if (CCarFXRenderer::IsCCPCPipelineAttached(pAtomic))
    {
        CCarFXRenderer::SetCustomFXAtomicRenderPipelinesVMICB(pAtomic, NULL);
    }

    if (!GetIsUpgrade() && GetIsTag())
        CTagManager::SetupAtomic(pAtomic);

    SetHasBeenPreRendered(true);
}

void CAtomicModelInfo::Init()
{
    CBaseModelInfo::Init();
}

void CAtomicModelInfo::DeleteRwObject()
{
    if (m_pRwObject)
    {
        RpGeometry *pGeom = RpAtomicGetGeometry((RpAtomic *)m_pRwObject);

        m_num2dEffects -= RpGeometryGetNum2dEffects(pGeom);

        RwFrame *pFrame = RpAtomicGetFrame((RpAtomic *)m_pRwObject);
        RpAtomicDestroy((RpAtomic *)m_pRwObject);
        RwFrameDestroy(pFrame);
        m_pRwObject = NULL;

        RemoveTexDictionaryRef();
        if (GetAnimFileIndex() != -1)
            CAnimManager::RemoveAnimBlockRef(GetAnimFileIndex());
    }
}

RpAtomic *CAtomicModelInfo::GetAtomicFromDistance(float dist)
{
    if (IsVisibleFromDistance(dist))
        return (RpAtomic *)m_pRwObject;

    return NULL;
}

RwObject *CAtomicModelInfo::CreateInstance(RwMatrix *pMatrix)
{
    if (m_pRwObject == NULL)
        return NULL;

    AddRef();

    RpAtomic *pAtomic = RpAtomicClone((RpAtomic *)m_pRwObject);
    RwFrame *pFrame = RwFrameCreate();
    *RwFrameGetMatrix(pFrame) = *pMatrix;
    RpAtomicSetFrame(pAtomic, pFrame);

    RemoveRef();

    return (RwObject *)pAtomic;
}

#ifdef NONMATCHING
// (near3, 2026-11-15) The second found block's edx (where the original's two found blocks both use ecx and share
// `mov eax, [esp+10h]; or [eax+12h], cx` and the epilogue) is a scratch-picker turn (#2612), downstream of the
// colouring: the original reloads pName in each loop (`mov eax, [esp+0D4h]`, `mov edx, [esp+0D0h]`), round-robin picks
// this draft doesn't make as pName is coloured into ebp, so the pointer reaches the found blocks elsewhere. That goes
// back to the unfolded first NULL tests, which keep bnt_'s and chss_'s addresses in ecx and ebp. Walking each table through an `UpgradePrefix *` local (one shared or one per table) changes nothing.
// (steam2, 2026-11-14) Steam's VC10 build (4ce530, certain) keeps both unfolded first NULL tests too (`cmp ecx, ebx`
// with bnt_'s address in ecx; the second table's first prefix reloaded from its slot), keeps `this` only in [ebp-4], and
// keeps the SECOND loop's index in a stack slot ([ebp-8], reloaded after each strncmp) where the first loop's is in esi;
// its frame is 4 bytes bigger than VC10's from this source (0xc0 against 0xbc). VC10 from this source folds both first
// tests and keeps both indexes in registers (81 masked instructions off). A separate `j` for the second loop, at its
// for or at the top, changes neither compiler. So both compilers see something that stops constant folding of the
// tables (as if their address escaped) and an extra 4-byte local for the second loop.
// (solo3, 2026-11-13) Why `this` and pName live on the stack: the original keeps bnt_'s and chss_'s addresses in ecx and
// ebp from the tables' stores to each loop's unfolded first NULL test, so with 0, 1, 2 and 12 in the other registers none
// is left. In a scratch file with the same shape, cl 13 folds that first test for a table of literals, of `extern const
// char[]`s, for a constructor-built table, a while loop, `(unsigned)p != 0`, `for (;;)` with the test and `break`
// inside, and a search loop with the found test after it; only a bound in the for (`i < N` with the NULL test inside)
// keeps a test, and that adds a `cmp edi, N`, which the original's latch doesn't have.
// (free1, 2026-11-13) 87 instructions off by sequence diff (most of it the order of the tables' stores, which follows
// from the registers). Walking each table with an `UpgradePrefix *` (119) or a while loop with i++ at its end (87)
// still folds the first prefix's NULL test that the original keeps (`cmp ecx, ebx` with the literal's address in ecx).
// The original tests the first prefix of each table for NULL before its loop, keeps `this` only on the stack and reloads
// pName for each call, and the two found blocks share their `or word ptr [eax + 12h], cx` and epilogue; here the first
// test is folded, `this` and pName stay in edi and ebp, and m_flags' store comes before the tables, not after (129 lines
// of the diff). Tried: const and non-const tables, the upgrade test after the tables, and one found block reached by goto.
// (asm12, 2026-11-16) SecuROM patched one instruction here, the `sub esp, 0BCh` at 4c4570 (the cracked exe has `nop;
// jmp` to its stub there, config/rewritten.csv 4c4570-4c4576), and our base has cl's instruction back: this draft's
// first 6 bytes are already the compact's. A patched function is cl's byte for byte everywhere else (#2526's table), so
// every difference left is the source's, none is SecuROM's, and once it matches it's an ordinary --accept, not
// --equivalent (the `[esp+0]` store of `this` is cl's form too, 1,825 times in untouched code).
struct UpgradePrefix
{
    const char *pPrefix;
    int32 id;
};

// (b4c, 2026-11-16) #2892's lever doesn't reach the folding: the tables passed to an inlined (__forceinline) search
// of one table, or of both, or through a pass-through inline, give the same code (a plain __inline search isn't inlined).
// (asm25, 2026-11-16) Still the first test folded, 87 masked: each table indexed through a pointer local (one shared
// and reassigned, or one per table), the prefix read into a local in the loop test (`(pPrefix = t[i].pPrefix) !=
// NULL`) and used for strncmp/strlen, and a dead `if (t[0].pPrefix == NULL) i = 0;` ahead of the first loop (all the
// same code); the first table filled from a second initialised one by memcpy (113).
// (steamdr, 2026-11-15) VC10 against Steam's 4ce530 from this text: 350 bytes (81 masked instructions), frame 0xbc
// against Steam's 0xc0, as steam2 found. No form tested.
// (asm2, 2026-11-15) An invented debug flag's dead stores of NULL into both first prefixes, a dead second def of i
// ahead of the first loop and a separate j for the second: no change (43 masked), the first NULL test still folds.
// (x3, 2026-11-16) The location lists don't help: libGTASA's tables are static (DW_OP_addr), i has no location, and
// this/pName are only r4/r5. Still 472 bytes, the first test folded, with: the tables filled by 46 assignments in
// place of the initialisers; their addresses escaping through `if (0)` (the loops then walk a pointer, 459-482); a
// dead `if (bDebug)` read of 4, 13, 26 or 40 table ids (no byte changes); `i < 14` or `i <= 0x7fffffff` with the NULL
// test as a `break` in the body (the test stays at the loop's top, unrotated: 451/465); the tables ahead of the
// upgrade test (stored before the `js`, 396), or the second table after it. REQUIREMENT: the store of bnt_'s and
// chss_'s addresses has to reach the rotated loops' entry tests as values the branch folding can't see (forwarded
// after it), while each loop stays rotated with its `[esp + edi*8 + k]` latch load.
// the prefix tables are locals here, built on the stack after the upgrade test, where Android's are static
void CAtomicModelInfo::SetupVehicleUpgradeFlags(const char *pName)
{
    if (GetIsUpgrade())
        return;

    UpgradePrefix pUpgradePrefixes[14] = {
        {"bnt_", VEH_UPGRADE_BONNET},        {"bntl_", VEH_UPGRADE_BONNET_LEFT},
        {"bntr_", VEH_UPGRADE_BONNET_RIGHT}, {"spl_", VEH_UPGRADE_SPOILER},
        {"wg_l_", VEH_UPGRADE_WING_LEFT},    {"wg_r_", VEH_UPGRADE_WING_RIGHT},
        {"fbb_", VEH_UPGRADE_FRONTBULLBAR},  {"bbb_", VEH_UPGRADE_BACKBULLBAR},
        {"lgt_", VEH_UPGRADE_FRONTLIGHTS},   {"rf_", VEH_UPGRADE_ROOF},
        {"nto_", VEH_UPGRADE_NITRO},         {"hydralics", VEH_UPGRADE_HYDRAULICS},
        {"stereo", VEH_UPGRADE_STEREO},      {NULL, 0},
    };
    UpgradePrefix pReplacementPrefixes[9] = {
        {"chss_", CAR_CHASSIS},   {"wheel_", CAR_WHEEL_RF}, {"exh_", CAR_EXHAUST},
        {"fbmp_", CAR_BUMPFRONT}, {"rbmp_", CAR_BUMPREAR},  {"misc_a_", CAR_MISC_A},
        {"misc_b_", CAR_MISC_B},  {"misc_c_", CAR_MISC_C},  {NULL, 0},
    };

    m_flags &= 0xff;

    int32 i;
    for (i = 0; pUpgradePrefixes[i].pPrefix != NULL; i++)
    {
        if (!strncmp(pUpgradePrefixes[i].pPrefix, pName, strlen(pUpgradePrefixes[i].pPrefix)))
        {
            m_flags |= MI_IS_UPGRADE | (pUpgradePrefixes[i].id << MI_UPGRADE_ID_SHIFT);
            return;
        }
    }

    for (i = 0; pReplacementPrefixes[i].pPrefix != NULL; i++)
    {
        if (!strncmp(pReplacementPrefixes[i].pPrefix, pName, strlen(pReplacementPrefixes[i].pPrefix)))
        {
            m_flags |= MI_IS_UPGRADE | MI_REPLACEMENT_UPGRADE | (pReplacementPrefixes[i].id << MI_UPGRADE_ID_SHIFT);
            return;
        }
    }
}
#endif

RwObject *CAtomicModelInfo::CreateInstance()
{
    if (m_pRwObject == NULL)
        return NULL;

    AddRef();

    RpAtomic *pAtomic = RpAtomicClone((RpAtomic *)m_pRwObject);
    RwFrame *pFrame = RwFrameCreate();
    RpAtomicSetFrame(pAtomic, pFrame);

    RemoveRef();

    return (RwObject *)pAtomic;
}

CTimeInfo *CTimeInfo::FindOtherTimeModel(const char *pName)
{
    char otherName[24];
    char *pIdentifier;
    int32 i;
    CBaseModelInfo *pModelInfo;
    CTimeInfo *pTimeInfo;

    strcpy(otherName, pName);

    if ((pIdentifier = strstr(otherName, "_nt")) != NULL)
    {
        strncpy(pIdentifier, "_dy", 4);
    }
    else if ((pIdentifier = strstr(otherName, "_dy")) != NULL)
    {
        strncpy(pIdentifier, "_nt", 4);
    }
    else
    {
        return NULL;
    }

    uint32 key = CKeyGen::GetUppercaseKey(otherName);

    for (i = 0; i < 20000; i++)
    {
        pModelInfo = CModelInfo::GetModelInfo(i);
        if (pModelInfo)
        {
            pTimeInfo = pModelInfo->GetTimeInfo();
            if (pTimeInfo)
            {
                if (pModelInfo->GetHashKey() == key)
                    break;
            }
        }
    }

    if (i == 20000)
        return NULL;

    m_otherModel = i;
    return pTimeInfo;
}

void CDamageAtomicModelInfo::Init()
{
    CAtomicModelInfo::Init();
    m_pDamageAtomic = NULL;
}

void CDamageAtomicModelInfo::SetDamagedAtomic(RpAtomic *pAtomic)
{
    m_pDamageAtomic = pAtomic;

    if (CCustomBuildingRenderer::IsCBPCPipelineAttached(pAtomic))
    {
        CCustomBuildingRenderer::AtomicSetup(pAtomic);
    }
    else if (CCarFXRenderer::IsCCPCPipelineAttached(pAtomic))
    {
        CCarFXRenderer::SetCustomFXAtomicRenderPipelinesVMICB(pAtomic, NULL);
    }
}

RwObject *CDamageAtomicModelInfo::CreateInstance(RwMatrix *pMatrix)
{
    if (m_bCreateDamagedVersion)
    {
        if (m_pDamageAtomic == NULL)
            return NULL;

        RpAtomic *pAtomic = RpAtomicClone(m_pDamageAtomic);
        RwFrame *pFrame = RwFrameCreate();
        *RwFrameGetMatrix(pFrame) = *pMatrix;
        RpAtomicSetFrame(pAtomic, pFrame);
        return (RwObject *)pAtomic;
    }

    return CAtomicModelInfo::CreateInstance(pMatrix);
}

RwObject *CDamageAtomicModelInfo::CreateInstance()
{
    if (m_bCreateDamagedVersion)
    {
        if (m_pDamageAtomic == NULL)
            return NULL;

        RpAtomic *pAtomic = RpAtomicClone(m_pDamageAtomic);
        RwFrame *pFrame = RwFrameCreate();
        RpAtomicSetFrame(pAtomic, pFrame);
        return (RwObject *)pAtomic;
    }

    return CAtomicModelInfo::CreateInstance();
}

void CDamageAtomicModelInfo::DeleteRwObject()
{
    if (m_pDamageAtomic)
    {
        RwFrame *pFrame = RpAtomicGetFrame(m_pDamageAtomic);
        RpAtomicDestroy(m_pDamageAtomic);
        RwFrameDestroy(pFrame);
        m_pDamageAtomic = NULL;
    }

    CAtomicModelInfo::DeleteRwObject();
}
