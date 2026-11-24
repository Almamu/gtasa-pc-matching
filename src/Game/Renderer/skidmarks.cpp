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
#include "../Control/replay.h"

// FAKEMATCH (#4061): declared here, not in its home Pad.h: Camera.cpp reads it, and a new symbol there breaks its
// 51a740/51b850 (no upward room)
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

    for (int32 C = 0; C < 32; C++)
    {
        aSkidmarks[C].Status = CActiveSkidmark::EMPTY;
        aSkidmarks[C].bUpdatedThisFrame = false;
    }

    for (int32 C = 0; C < 16; C++)
    {
        SkidmarkIndexList[C * 6 + 0] = C * 2;
        SkidmarkIndexList[C * 6 + 1] = C * 2 + 2;
        SkidmarkIndexList[C * 6 + 2] = C * 2 + 1;

        SkidmarkIndexList[C * 6 + 3] = C * 2 + 1;
        SkidmarkIndexList[C * 6 + 4] = C * 2 + 2;
        SkidmarkIndexList[C * 6 + 5] = C * 2 + 3;
    }
}

void CSkidmarks::Shutdown()
{
    RwTextureDestroy(gpSkidTex);
    gpSkidTex = NULL;
}

void CSkidmarks::Clear()
{
    for (int32 C = 0; C < 32; C++)
    {
        aSkidmarks[C].Status = CActiveSkidmark::EMPTY;
        aSkidmarks[C].bUpdatedThisFrame = false;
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
        case CActiveSkidmark::ACTIVE:
            if (!aSkidmarks[C].bUpdatedThisFrame)
            {
                aSkidmarks[C].Status = CActiveSkidmark::INACTIVE;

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
        case CActiveSkidmark::INACTIVE:
            if (CTimer::GetTimeInMilliseconds() > aSkidmarks[C].RemoveTime)
            {
                aSkidmarks[C].Status = CActiveSkidmark::EMPTY;
            }
            break;
        }

        aSkidmarks[C].bUpdatedThisFrame = false;
    }
}

// Matched (asm9, 2026-11-16) with an invented part, tagged FAKEMATCH (#2732); its dead block was dropped by c2t
// (below), and the by-index store that replaced it is tagged in its place. The draft was 5 bytes off: the loop's
// latch steps came SidesX, aPoints, vertex where the original has SidesX, vertex, aPoints (the steps follow each
// stride's last address computation, so the second vertex's address has to be computed before the second SetPos reads
// aPoints), and every form that did that (`vert + 1`, `&vert[1]`, a second pointer, `vert` reassigned) made cl unroll
// the loop four times (1184-1191 bytes). A dead debug block storing a constant through an index-computed vertex address
// keeps the loop rolled (the unroller still sees it); with a second pointer that left 4 bytes, the first x sum's
// operands (both pointer temporaries tie at rank c008), and a second dead store, of the first vertex's U by index,
// turns that round too. The second pointer is the DWARF's `vert` reassigned (fm2: libGTASA's rows, see below).
// (epsites, 2026-11-16) With `vert` reassigned the second dead store isn't needed: either one alone matches. With no
// dead block every pSkidmark/aSkidmarks[C] mix is unrolled (1184-1364 bytes). Of Android's by-index reads, only the
// switch's `aSkidmarks[C].Type` keeps the bytes (each other site alone: 24-540 bytes, no pair returns to 0).
// The cases are in the original's order (bloody, muddy, sandy, default; Android's reads the colours crossed); the
// alpha is stored back into the Int16 Brightness before packing, and the other members are read through Android's
// pSkidmark.
// (c2t, 2026-11-24) The dead block is gone: the first vertex's U, stored live by index after its V (Android's
// address form for the second vertex), keeps the loop rolled, and the latch steps and the x sum's operands come out
// as the original's. Stored by index in its usual place (before V) it's 4 bytes longer; the second vertex's U by
// index instead is 30-44 bytes off in every setter order (the latch), and the first vertex set wholly by index
// differs in every order. (aud49, 2026-11-24) The store is live but still steers: the same vertex goes through `vert`
// for its other three setters, Android sets it wholly through `vert` (U before V) and the DWARF has the one `vert`,
// so the address form and the place are there only for cl's unroller, and the store stays tagged.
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

        if (pSkidmark->Status != CActiveSkidmark::EMPTY && pSkidmark->NumPoints >= 1)
        {
            // Accepted as the original's: RV, PC's own code excludes mobile's form
            // (maintainer, 2026-11-20, #3296; was FAKEMATCH #3489).
            // libGTASA's DWARF declares skidColor as a CRGBA (451, as Android's
            // CRGBA skidColor(0, 0, 0, 255)); with that form cl calls PC's out-of-line CRGBA::CRGBA and differs (475 bytes)
            RwRGBA skidColor = {0, 0, 0, 255};

            switch (aSkidmarks[C].Type)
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

            int16 OverAllI;

            if (pSkidmark->Status == CActiveSkidmark::ACTIVE ||
                CTimer::GetTimeInMilliseconds() < pSkidmark->FadeOutTime)
            {
                OverAllI = 255;
            }
            else
            {
                OverAllI = 255 * (pSkidmark->RemoveTime - CTimer::GetTimeInMilliseconds()) /
                           (pSkidmark->RemoveTime - aSkidmarks[C].FadeOutTime);
            }

            const int32 numPoints = pSkidmark->NumPoints;

            for (int32 Point = 0; Point <= numPoints; Point++)
            {
                int16 Brightness = 128;

                if (Point == 0 || (Point == numPoints && pSkidmark->Status == CActiveSkidmark::INACTIVE))
                    Brightness = 0;

                Brightness = (Brightness * OverAllI) >> 8;

                RwIm3DVertex *vert = &TempVertexBuffer.m_3d[Point * 2];

                RwIm3DVertexSetRGBA(vert, skidColor.red, skidColor.green, skidColor.blue, Brightness);
                RwIm3DVertexSetPos(vert, pSkidmark->aPoints[Point].x + pSkidmark->SidesX[Point],
                                   pSkidmark->aPoints[Point].y + pSkidmark->SidesY[Point],
                                   pSkidmark->aPoints[Point].z + 0.1f);
                RwIm3DVertexSetV(vert, Point * 5.01f);
                // FAKEMATCH (#2732): the first vertex's U is stored by index, not through `vert`, and after its V: cl's
                // unroller keeps a loop rolled when it stores a constant through an address computed from the counter,
                // and through `vert` alone it copies this loop four times; before V it's 4 bytes longer (c2t,
                // 2026-11-24; was a dead debug block)
                RwIm3DVertexSetU(&TempVertexBuffer.m_3d[Point * 2], 0.0f);

                // The DWARF's one `vert` (line 506) moves on to the second vertex: libGTASA's rows for its setters
                // (515, 516-518, 519, 520) are laid out as the first vertex's (507, 508-510, 511, 512), one line for
                // the colour and three for the position, which Android's `&TempVertexBuffer.m_3d[Point * 2 + 1]`
                // arguments don't fit, and 513-514 leave a row-less line for this assignment. It computes the second
                // address before the second SetPos reads aPoints, which gives the original's latch steps (SidesX,
                // vertex, aPoints).
                vert = &TempVertexBuffer.m_3d[Point * 2 + 1];
                RwIm3DVertexSetRGBA(vert, skidColor.red, skidColor.green, skidColor.blue, Brightness);
                RwIm3DVertexSetPos(vert, pSkidmark->aPoints[Point].x - pSkidmark->SidesX[Point],
                                   pSkidmark->aPoints[Point].y - pSkidmark->SidesY[Point],
                                   pSkidmark->aPoints[Point].z + 0.1f);
                RwIm3DVertexSetU(vert, 1.0f);
                RwIm3DVertexSetV(vert, Point * 5.01f);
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

void CSkidmarks::RegisterOne(UInt32 ID, const CVector &Coors, float CarFrontX, float CarFrontY, bool *pMuddy,
                             bool *pBloody, float Width)
{
    eSkidmarkType type = SKIDMARKTYPE_DEFAULT;

    if (*pBloody)
        type = SKIDMARKTYPE_BLOODY;
    else if (*pMuddy)
        type = SKIDMARKTYPE_MUDDY;

    RegisterOne(ID, Coors, CarFrontX, CarFrontY, type, pBloody, Width);
}

void CSkidmarks::RegisterOne(UInt32 ID, const CVector &Coors, float CarFrontX, float CarFrontY, eSkidmarkType Type,
                             bool *pBloody, float Width)
{
    int32 C;

    if (CReplay::Mode == REPLAY_MODE_PLAYBACK)
        return;

    // both searches are whiles with the test in their condition, not Android's fors with a break: the original's line
    // table has each loop's exit at its keyword's column and the second's C++ on a line of its own (706:5), and its
    // bound is a 16-character name, not 32 (columns 704:11 to :30 and 714:24 to :48)
    C = 0;
    while (C < 32 && !(aSkidmarks[C].Status == CActiveSkidmark::ACTIVE && aSkidmarks[C].ID == ID))
        C++;

    if (C < 32)
    {
        CActiveSkidmark *pSkidmark = &aSkidmarks[C];

        if ((pSkidmark->Type == SKIDMARKTYPE_BLOODY) != *pBloody)
        {
            pSkidmark->Status = CActiveSkidmark::INACTIVE;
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
                    pSkidmark->Status = CActiveSkidmark::INACTIVE;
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

        while (C < 32 && aSkidmarks[C].Status != CActiveSkidmark::EMPTY)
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

            pSkidmark->Status = CActiveSkidmark::ACTIVE;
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
