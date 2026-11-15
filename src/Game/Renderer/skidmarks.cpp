#include "skidmarks.h"

#include <rwcore.h>

#include "color.h"
#include "Sprite.h"
#include "../Core/Camera.h"
#include "../Core/Timer.h"
#include "../Pipes/CustomBuildingRenderer.h"
#include "../RwStuff/TxdStore.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855190-855230, #383)
#include "../Vehicles/handlingMgr.h"

class CReplay
{
public:
    static char Mode;
};

// defined in Pad.cpp; where the original declared it is unknown
void LittleTest();

CActiveSkidmark CSkidmarks::aSkidmarks[32];

RwRGBA SKID_COLOR_DEFAULT = {0, 0, 0, 255};
RwRGBA SKID_COLOR_SAND = {69, 69, 61, 255};
RwRGBA SKID_COLOR_MUD = {45, 31, 4, 255};
RwRGBA SKID_COLOR_BLOOD = {32, 0, 0, 255};

static RwTexture *gpSkidTex;
static RwImVertexIndex SkidmarkIndexList[96];

void CSkidmarks::Init()
{
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(CTxdStore::FindTxdSlot("particle"));

    gpSkidTex = RwTextureRead("particleskid", NULL);

    CTxdStore::PopCurrentTxd();

    for (int32 i = 0; i < 32; i++)
    {
        aSkidmarks[i].Status = 0;
        aSkidmarks[i].bUpdatedThisFrame = false;
    }

    for (int32 i = 0; i < 16; i++)
    {
        SkidmarkIndexList[i * 6 + 0] = i * 2;
        SkidmarkIndexList[i * 6 + 1] = i * 2 + 2;
        SkidmarkIndexList[i * 6 + 2] = i * 2 + 1;

        SkidmarkIndexList[i * 6 + 3] = i * 2 + 1;
        SkidmarkIndexList[i * 6 + 4] = i * 2 + 2;
        SkidmarkIndexList[i * 6 + 5] = i * 2 + 3;
    }
}

void CSkidmarks::Shutdown()
{
    RwTextureDestroy(gpSkidTex);
    gpSkidTex = NULL;
}

void CSkidmarks::Clear()
{
    for (int32 i = 0; i < 32; i++)
    {
        aSkidmarks[i].Status = 0;
        aSkidmarks[i].bUpdatedThisFrame = false;
    }
}

void CSkidmarks::Update()
{
    for (int32 C = 0; C < 32; C++)
    {
        // pSkidmark is Android's (unused there). The original reads NumPoints through both names: its first test is
        // scheduled above the Status store, as only a read through aSkidmarks[C] (the store's own name) can be, and the
        // second is a separate memory compare, where a second read through the same name would share the first's load
        CActiveSkidmark *pSkidmark = &aSkidmarks[C];

        switch (aSkidmarks[C].Status)
        {
        case 1:
            if (!aSkidmarks[C].bUpdatedThisFrame)
            {
                aSkidmarks[C].Status = 2;

                if (aSkidmarks[C].NumPoints < 4)
                {
                    aSkidmarks[C].FadeOutTime = CTimer::GetTimeInMilliseconds() + 2500;
                    aSkidmarks[C].RemoveTime = CTimer::GetTimeInMilliseconds() + 5000;
                }
                else if (pSkidmark->NumPoints < 9)
                {
                    aSkidmarks[C].FadeOutTime = CTimer::GetTimeInMilliseconds() + 5000;
                    aSkidmarks[C].RemoveTime = CTimer::GetTimeInMilliseconds() + 10000;
                }
                else
                {
                    aSkidmarks[C].FadeOutTime = CTimer::GetTimeInMilliseconds() + 10000;
                    aSkidmarks[C].RemoveTime = CTimer::GetTimeInMilliseconds() + 20000;
                }
            }
            break;
        case 2:
            if (CTimer::GetTimeInMilliseconds() > aSkidmarks[C].RemoveTime)
            {
                aSkidmarks[C].Status = 0;
            }
            break;
        }

        aSkidmarks[C].bUpdatedThisFrame = false;
    }
}

#ifdef NONMATCHING
// (unroll, 2026-11-15) Why the pointer forms unroll (symptom 2026-11-15-2159-*): cl's unroller keeps a loop rolled
// when it stores a constant through an address computed straight from the counter. Here that is only the second
// vertex's `RwIm3DVertexSetU(&m_3d[Point * 2 + 1], 1.0f)`; stores through `vert`, `vert + 1` or a second pointer local
// don't count, and the loop's 11 memory loads against 12 stores don't stop it either. So the original needs that
// constant store (or the first vertex's 0.0f) addressed by index AND the vertex address computed before the second
// SetPos reads aPoints. Measured: `vert = &m_3d[Point * 2 + 1];` reassigned ahead of the second vertex, with the
// second SetU kept as Android's, is 34 bytes (the schedule is the original's; only the latch order and the 1.0f
// store's place differ, since that store is now the vertex's last address); the first SetU by index with the second
// vertex as `vert + 1`, `&vert[1]` or a second local stays rolled with the original's step order but reschedules the
// second vertex (178-182 bytes); in the reassigned form, the second SetU moved ahead of its SetPos is 152. The DWARF has one `vert`
// (line 506), so none of these is backed.
// (latch, 2026-11-15) The steps follow each stride's LAST address computation in the body (symptom
// 2026-11-15-2130-*): Android's `&m_3d[Point * 2 + 1]` computes the vertex address last, in the final SetV, after the
// second SetPos reads aPoints, so the vertex steps last. The original's SidesX, vertex, aPoints needs the second
// vertex's address computed before those aPoints reads and written through. A second pointer local
// (`RwIm3DVertex *vert2 = &m_3d[Point * 2 + 1]` ahead of its SetRGBA) does that, but like `vert + 1` the unroller then
// copies the loop four times (1184 bytes). Requirement: that order without the unrolling (loop_unroll 1074650f).
// (ivsr, 2026-11-15) The latch steps' order is the loop optimiser's, and the statements' order doesn't move it (12
// orders of three uses in tiny cases, t9). What moves it is the second vertex's address: in a tiny copy of this loop
// (t10) one vertex, or the second as `v[1]`, gives the original's order (SidesX, vertex, aPoints), and the second as
// `m_3d[Point * 2 + 1]` (Android's text, and `[1 + Point * 2]` or `&m_3d[Point * 2] + 1`, all 5 bytes here) gives
// ours (SidesX, aPoints, vertex): its induction expression is merged with the first vertex's and the merged one is
// stepped after aPoints. `vert + 1` here gets the original's order but cl then unrolls the loop four times (1191
// bytes). So the requirement is the second vertex addressed from the first without the unrolling.
// (small, 2026-11-15) Still 5 bytes (the steps' order) with a `CVector &pt = pSkidmark->aPoints[Point];` reference
// local (before or after `vert`) for the six point reads, and with `vert` declared ahead of Brightness; the second
// vertex as `vert + 1` or `&vert[1]` is 1191 bytes off. Android's loop body is ours statement for statement.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: source (loop optimiser). the loop pointer
// points 4 bytes further into each skidmark ([esi+0Ah] against [ebp+0Eh]): the induction base is another member
// [64/316]
// Everything lines up but the registers: the original walks the marks with esi on RemoveTime, 0xc79bf4, and keeps NumPoints
// in bp, where this walks them with ebp on FadeOutTime and rereads NumPoints. Reading each of Status, NumPoints, Type,
// FadeOutTime and RemoveTime through pSkidmark or through aSkidmarks[C] moves the walking offset between 0x148 and 0x150, but none of 128
// combinations started the loop with the right register. The cases are in the original's order (its blocks run bloody, muddy,
// sandy, default, which the data check confirms by the colour each block reads); Android's order reads the colours
// crossed.
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: 54 -> 48 only by setting the second vertex's U and V before its position (the first keeps position first). Not kept.
// (solo6, 2026-11-14) 316 bytes to 5. The original truncates the alpha to 16 bits before packing it (`sar ecx, 8; movsx
// ecx, cx`), where `(Brightness * OverAllI) >> 8` in the macro let cl fold the shift into the packing's (`and ecx,
// 0ffffff00h`): the product is stored back into Brightness, an Int16 (an Int16 local of its own is 9 bytes off, a cast
// 25). Then the members through pSkidmark, the inner loop's included, which gives the original's registers (esi for the
// walking pointer, bp for NumPoints); a sweep of the read sites (aSkidmarks[C] or pSkidmark, 256 groupings) puts the
// pointer on RemoveTime, as the original's, only with both RemoveTime reads through pSkidmark and exactly one of the
// two FadeOutTime reads through aSkidmarks[C] (either one). Left: the second vertex's x store is scheduled before the
// vertex pointer's `add eax, 48h` here and after it in the original (and the aPoints pointer's step after both). Not
// moved by: either order of the first position's sums (Android's is kept), every order of either vertex's four
// statements, the vertex pointer reused, stepped or a second local for the second vertex, no `vert` local, the alpha
// statement anywhere between the test and the first macro.
// (solo46, 2026-11-14) The scheduler log says what's left: at the loop's end the three pointer steps (`add esi, 4`,
// `add edx, 0Ch`, `add eax, 48h`) all have prio 5120 and are ready together, so they issue in their order in the
// block, esi, edx, eax, with the y store between the last two; the original's esi, eax, edx means its steps were
// made in another order. Not moved by: any order of the second vertex's four statements (23), of the first's (23,
// 2 at best), or `vert` declared ahead of Brightness. The DWARF's tempRGBA and tempV3d block locals are the mobile
// RW macros' (Android's OpenGL headers), not PC's.
// (solo94, 2026-11-14) By #2528's pick rule the three steps (n41-43: prio 5120, height 4, one successor each) are a
// true tie, so block order decides, and the original's `add eax, 48h` ahead of `add edx, 0Ch`, with the last fstp
// after it as [eax - 24h], needs the vertex pointer's step emitted before aPoints' by the loop optimiser, or that
// fstp's anti edge folded away (the folds the log doesn't mark). Neither follows the statements: all 24 orders of the
// first vertex's four statements, the sums' operands swapped (x, y or both), `m_3d[2 * Point]` and `m_3d + Point * 2`
// keep esi, edx, eax (5 bytes or worse), and 1 to 4 `* 1.0f` probes ahead of the loop (C2's later temporaries
// renumbered) don't move them.
void CSkidmarks::Render()
{
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)TRUE);

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void *)RwTextureGetRaster(gpSkidTex));

    for (int32 C = 0; C < 32; C++)
    {
        CActiveSkidmark *pSkidmark = &aSkidmarks[C];

        if (pSkidmark->Status != 0 && pSkidmark->NumPoints >= 1)
        {
            RwRGBA skidColor = {0, 0, 0, 255};

            switch (pSkidmark->Type)
            {
            case SKIDMARKTYPE_BLOODY:
                skidColor = SKID_COLOR_BLOOD;
                break;
            case SKIDMARKTYPE_MUDDY:
                skidColor = SKID_COLOR_MUD;
                break;
            case SKIDMARKTYPE_SANDY:
                skidColor = SKID_COLOR_SAND;
                break;
            case SKIDMARKTYPE_DEFAULT:
                skidColor = SKID_COLOR_DEFAULT;
                break;
            }

            float dayNightLightingMult = 1.0f - cbrGetDayNightBalanceParam();
            dayNightLightingMult = dayNightLightingMult * 0.6f + 0.4f;

            float colMult = dayNightLightingMult;

            skidColor.red = skidColor.red * colMult;
            skidColor.green = skidColor.green * colMult;
            skidColor.blue = skidColor.blue * colMult;

            Int16 OverAllI;

            if (pSkidmark->Status == 1 || CTimer::GetTimeInMilliseconds() < pSkidmark->FadeOutTime)
            {
                OverAllI = 255;
            }
            else
            {
                OverAllI = 255 * (pSkidmark->RemoveTime - CTimer::GetTimeInMilliseconds()) /
                           (pSkidmark->RemoveTime - aSkidmarks[C].FadeOutTime);
            }

            int32 numPoints = pSkidmark->NumPoints;

            for (int32 Point = 0; Point <= numPoints; Point++)
            {
                Int16 Brightness = 128;

                if (Point == 0 || (Point == numPoints && pSkidmark->Status == 2))
                    Brightness = 0;

                Brightness = (Brightness * OverAllI) >> 8;

                RwIm3DVertex *vert = &TempVertexBuffer.m_3d[Point * 2];

                RwIm3DVertexSetRGBA(vert, skidColor.red, skidColor.green, skidColor.blue, Brightness);
                RwIm3DVertexSetPos(vert, pSkidmark->aPoints[Point].x + pSkidmark->SidesX[Point],
                                   pSkidmark->aPoints[Point].y + pSkidmark->SidesY[Point],
                                   pSkidmark->aPoints[Point].z + 0.1f);
                RwIm3DVertexSetU(vert, 0.0f);
                RwIm3DVertexSetV(vert, Point * 5.01f);

                RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[Point * 2 + 1], skidColor.red, skidColor.green,
                                    skidColor.blue, Brightness);
                RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[Point * 2 + 1],
                                   pSkidmark->aPoints[Point].x - pSkidmark->SidesX[Point],
                                   pSkidmark->aPoints[Point].y - pSkidmark->SidesY[Point],
                                   pSkidmark->aPoints[Point].z + 0.1f);
                RwIm3DVertexSetU(&TempVertexBuffer.m_3d[Point * 2 + 1], 1.0f);
                RwIm3DVertexSetV(&TempVertexBuffer.m_3d[Point * 2 + 1], Point * 5.01f);
            }

            LittleTest();

            if (RwIm3DTransform(TempVertexBuffer.m_3d, pSkidmark->NumPoints * 2 + 2, NULL, rwIM3D_VERTEXUV))
            {
                RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, SkidmarkIndexList, pSkidmark->NumPoints * 6);
                RwIm3DEnd();
            }
        }
    }

    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
}
#endif

void CSkidmarks::RegisterOne(UInt32 ID, const CVector &Coors, float CarFrontX, float CarFrontY, bool *pMuddy,
                             bool *pBloody, float Width)
{
    eSkidmarkType Type = SKIDMARKTYPE_DEFAULT;

    if (*pBloody)
        Type = SKIDMARKTYPE_BLOODY;
    else if (*pMuddy)
        Type = SKIDMARKTYPE_MUDDY;

    RegisterOne(ID, Coors, CarFrontX, CarFrontY, Type, pBloody, Width);
}

void CSkidmarks::RegisterOne(UInt32 ID, const CVector &Coors, float CarFrontX, float CarFrontY, eSkidmarkType Type,
                             bool *pBloody, float Width)
{
    int32 C;

    if (CReplay::Mode == 1)
        return;

    // both searches are whiles with the test in their condition, not Android's fors with a break: the original's line
    // table has each loop's exit at its keyword's column and the second's C++ on a line of its own (706:5), and its
    // bound is a 16-character name, not 32 (columns 704:11 to :30 and 714:24 to :48)
    C = 0;
    while (C < 32 && !(aSkidmarks[C].Status == 1 && aSkidmarks[C].ID == ID))
        C++;

    if (C < 32)
    {
        CActiveSkidmark *pSkidmark = &aSkidmarks[C];

        if ((pSkidmark->Type == SKIDMARKTYPE_BLOODY) != *pBloody)
        {
            pSkidmark->Status = 2;
            pSkidmark->FadeOutTime = CTimer::GetTimeInMilliseconds() + 10000;
            pSkidmark->RemoveTime = CTimer::GetTimeInMilliseconds() + 20000;
        }
        else
        {
            pSkidmark->bUpdatedThisFrame = true;

            if (CTimer::GetTimeInMilliseconds() - pSkidmark->LastPointStoredTime > 100)
            {
                pSkidmark->LastPointStoredTime = CTimer::GetTimeInMilliseconds();

                if (pSkidmark->NumPoints < 15)
                {
                    pSkidmark->NumPoints++;
                    pSkidmark->aPoints[pSkidmark->NumPoints] = Coors;

                    float SideX = pSkidmark->aPoints[pSkidmark->NumPoints].y -
                                  pSkidmark->aPoints[pSkidmark->NumPoints - 1].y;
                    float SideY = -pSkidmark->aPoints[pSkidmark->NumPoints].x +
                                  pSkidmark->aPoints[pSkidmark->NumPoints - 1].x;

                    float Length = CMaths::Sqrt(SideX * SideX + SideY * SideY);

                    // the 1.0f arm first: the original's divides are six lines below each if (636, 642), and the PC
                    // code's test ah, 41h; jp is <= (libGTASA's ble would be !(Length > 0.0f), a je here)
                    if (Length <= 0.0f)
                    {
                        SideX = 1.0f;
                    }
                    else
                    {
                        SideX /= Length;
                        SideY /= Length;
                    }

                    Length = CMaths::Sqrt(CarFrontX * CarFrontX + CarFrontY * CarFrontY);

                    if (Length <= 0.0f)
                    {
                        CarFrontX = 1.0f;
                    }
                    else
                    {
                        CarFrontX /= Length;
                        CarFrontY /= Length;
                    }

                    float Dot = CMaths::Abs(SideX * CarFrontX + SideY * CarFrontY);
                    SideX *= (1.0f + Dot);
                    SideY *= (1.0f + Dot);

                    SideX *= Width;
                    SideY *= Width;

                    pSkidmark->SidesX[pSkidmark->NumPoints] = 0.5f * SideX;
                    pSkidmark->SidesY[pSkidmark->NumPoints] = 0.5f * SideY;

                    if (pSkidmark->NumPoints == 1)
                    {
                        pSkidmark->SidesX[0] = pSkidmark->SidesX[1];
                        pSkidmark->SidesY[0] = pSkidmark->SidesY[1];
                    }

                    if (pSkidmark->NumPoints > 8)
                        *pBloody = false;
                }
                else
                {
                    pSkidmark->Status = 2;
                    pSkidmark->LastPointStoredTime = CTimer::GetTimeInMilliseconds();
                    pSkidmark->FadeOutTime = CTimer::GetTimeInMilliseconds() + 10000;
                    pSkidmark->RemoveTime = CTimer::GetTimeInMilliseconds() + 20000;
                    *pBloody = false;
                }
            }
            else
            {
                pSkidmark->aPoints[pSkidmark->NumPoints] = Coors;
            }
        }
    }
    else
    {
        int32 C = 0;

        while (C < 32 && aSkidmarks[C].Status != 0)
        {
            C++;
        }

        if (C >= 32)
        {
            Int32 Test, BestTest = -1;
            UInt32 BestTime = 0xFFFFFFFF;

            for (Test = 0; Test < 32; Test++)
            {
                if (!aSkidmarks[Test].bUpdatedThisFrame)
                {
                    if (aSkidmarks[Test].LastPointStoredTime < BestTime)
                    {
                        CVector Center =
                            (aSkidmarks[Test].aPoints[0] + aSkidmarks[Test].aPoints[aSkidmarks[Test].NumPoints]) * 0.5f;
                        float Radius = (aSkidmarks[Test].aPoints[0] - Center).Magnitude();

                        if (!TheCamera.IsSphereVisible(Center, Radius))
                        {
                            BestTime = aSkidmarks[Test].LastPointStoredTime;
                            BestTest = Test;
                        }
                    }
                }
            }

            if (BestTest >= 0)
                C = BestTest;
        }

        if (C < 32)
        {
            CActiveSkidmark *pSkidmark = &aSkidmarks[C];

            pSkidmark->Status = 1;
            pSkidmark->ID = ID;
            pSkidmark->aPoints[0] = Coors;
            pSkidmark->SidesX[0] = 0.0f;
            pSkidmark->SidesY[0] = 0.0f;
            pSkidmark->bUpdatedThisFrame = true;
            pSkidmark->NumPoints = 0;
            pSkidmark->LastPointStoredTime = CTimer::GetTimeInMilliseconds() - 1000;

            if (*pBloody)
                pSkidmark->Type = SKIDMARKTYPE_BLOODY;
            else
                pSkidmark->Type = Type;
        }
        else
        {
            *pBloody = false;
        }
    }
}
