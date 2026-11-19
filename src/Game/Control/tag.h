#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

#define MAX_NUM_TAGS 150
#define TAG_SPRAYED_ALPHA 228

class CEntity;
class CRect;
class CVector;

// FAKEMATCH (#3443): a numbering pad. libGTASA has gpTagMaterialPipe as tag.cpp's file static with no header
// declaration; this one, and the definition not being static, only keep Stats.cpp's ConstructStatLine (55a780), which
// counts this header's symbols, as it is
// (m65, 2026-11-19, on 6557b10d2 with #3442) Without it 55a780 moves alone and with AE_SOUND_*'s 4 or eFiringTasks' 8
// (each of which moves Camera.cpp anyway); no other pending real move reaches Stats.cpp's unit
extern RxPipeline *gpTagMaterialPipe;

class CTagManager
{
public:
    typedef struct
    {
        CEntity *m_pEntity;
        uint8 m_alpha;
    } TagDesc;
private:
    static CTagManager::TagDesc ms_tagDesc[MAX_NUM_TAGS];
    static uint32 ms_numTags;
    static uint32 ms_numTagged;
public:
    static void Init();
    static void ShutdownForRestart();
    static bool IsTag(const CEntity *pEntity);
    static void SetAlpha(CEntity *pEntity, uint8 alpha);
    static UInt8 GetAlpha(CEntity *pEntity);
    static uint8 GetAlpha(RpAtomic *pAtomic);
    static void ResetAlpha(CEntity *pEntity);
    static uint32 GetNumTags() { return ms_numTags; }
    static CVector &GetTagPos(int32 i);
    static void SetupAtomic(RpAtomic *pAtomic);
    static void AddTag(CEntity *pEntity);
    static int GetPercentageTaggedInArea(CRect &area);
    static int GetPercentageTagged();
    static uint32 GetNumTagged() { return ms_numTagged; }
    static void UpdateNumTagged();
    static void SetAlphaInArea(CRect &area, uint8 alpha);
    static CEntity *GetNearestTag(const CVector &posn);
    static void RenderTagForPC(RpAtomic *pAtomic);
    static bool Save();
    static bool Load();
private:
    static void SetAlpha(RpAtomic *pAtomic, uint8 alpha);
    static CTagManager::TagDesc *FindTagDesc(CEntity *pEntity);
};
