// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Effects/fxList.h"
#include "../Maths/Vector.h"

class CObject;

// The DWARF's anonymous enum (WaterCreatures.h:37): the index into WaterCreatureManager_c::ms_waterCreatureInfos
enum
{
    WC_FISH1,
    WC_FISH2,
    WC_FISH3,
    WC_JELLYFISH1,
    WC_JELLYFISH2,
    WC_TURTLE,
    WC_DOLPHIN,
    MAX_WATER_CREATURE_MODELS,
};

// 0x2c bytes
typedef struct
{
    uint16 *pModelIndex;
    uint8 minNum;
    uint8 maxNum;
    float minDepth;
    float minSpacing;
    float minGrouping;
    float maxGrouping;
    float minSpeed;
    float maxSpeed;
    float maxTurnAngle;
    float turnFreq;
    float collCheckDist;
} WaterCreatureInfo_t;

// 0x34 bytes
class WaterCreature_c : private ListItem_c
{
    friend class WaterCreatureManager_c;

    CObject *m_pObject;  // 0x8
    uint8 m_id;  // 0xc
    bool8 m_delete;  // 0xd
    int8 m_speedBurstMult;  // 0xe
    uint16 m_speedBurstTime;  // 0x10
    uint16 m_speedBurstLength;  // 0x12
    float m_speed;  // 0x14
    float m_speedBurst;  // 0x18
    WaterCreature_c *m_pLeader;  // 0x1c
    CVector m_offsetPos;  // 0x20
    float m_targetHeading;  // 0x2c
    bool8 m_processingCollision;  // 0x30

public:
    WaterCreature_c();
    ~WaterCreature_c();
    bool8 Init(int32 id, CVector *pos, WaterCreature_c *pLeader, float waterLevel, float waterDepth);
    void Exit();
    void Update(float deltaTime);
};

class WaterCreatureManager_c
{
    friend class WaterCreature_c;

    static WaterCreatureInfo_t ms_waterCreatureInfos[MAX_WATER_CREATURE_MODELS];
    WaterCreature_c m_waterCreatureItems[128];
    List_c m_waterCreaturePool;  // 0x1a00
    List_c m_waterCreatureList;  // 0x1a0c
    int32 m_lastUpdateTime;  // 0x1a18

public:
    WaterCreatureManager_c();
    ~WaterCreatureManager_c();
    bool8 Init();
    void Exit();
    void Update(float deltaTime);
    int32 TryToFreeUpWaterCreatures(int32 numToFree);

private:
    int32 GetRandomWaterCreatureId();
    bool8 CanAddWaterCreatureAtPos(int32 id, CVector pos);
    void TryToExitGroup(WaterCreature_c *pWaterCreature);
};

extern WaterCreatureManager_c g_waterCreatureMan;
