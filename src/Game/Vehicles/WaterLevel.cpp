#include "WaterLevel.h"
#include "../Core/Camera.h"
#include "../Core/FileLoader.h"
#include "../Core/FileMgr.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"
#include "../Renderer/Sprite.h"
#include "../Renderer/weather.h"
#include "../Renderer/worldscan.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/setup.h"
#include <rwcore.h>
#include <stdio.h>
#include <string.h>

extern "C"
{
    int32 DETAILEDWATERDIST = 48;
}

Int32 CWaterLevel::m_nNumOfWaterTriangles;
Int32 CWaterLevel::m_nNumOfWaterQuads;
CWaterTriangle CWaterLevel::m_aTriangles[6];
CWaterQuad CWaterLevel::m_aQuads[301];
Int32 CWaterLevel::m_nNumOfWaterVertices;
CWaterVertex CWaterLevel::m_aVertices[1021];
UInt16 CWaterLevel::m_QuadsAndTrianglesInEachBlock[12][12];
UInt16 CWaterLevel::m_QuadsAndTrianglesList[700];
Int32 CWaterLevel::m_ElementsOnQuadsAndTrianglesList;
Int32 CWaterLevel::m_NumBlocksOutsideWorldToBeRendered;
Int16 CWaterLevel::m_BlocksToBeRenderedOutsideWorldX[70];
Int16 CWaterLevel::m_BlocksToBeRenderedOutsideWorldY[70];
Int32 CWaterLevel::m_nWaterConfiguration;
UInt32 CWaterLevel::m_nWaterTimeOffset;

extern "C"
{
    RwTexture *gpWaterTex;
    RwTexture *gpSeaBedTex;
    RwTexture *gpWaterWakeTex;
}

bool IsOnScreen(const CVector &In, float Radius, bool ClipFarPlane);

// defined in RwStuff (DefinedState) and Pad.cpp (LittleTest); where the original declared them is unknown
void DefinedState();
void LittleTest();

void CWaterLevel::FixVertexOnToLine(CWaterVertex *pVertex, CWaterVertex *pLineVertex1, CWaterVertex *pLineVertex2,
                                    float *pTotalChange)
{
    float OldVal1 = pVertex->m_P.m_BigWaves;
    float OldVal2 = pVertex->m_P.m_SmallWaves;

    if (pLineVertex1->m_X == pLineVertex2->m_X)
    {
        if (pVertex->m_X == pLineVertex1->m_X)
        {
            Int32 MinY = pLineVertex1->m_Y < pLineVertex2->m_Y ? pLineVertex1->m_Y : pLineVertex2->m_Y;
            Int32 MaxY = pLineVertex1->m_Y > pLineVertex2->m_Y ? pLineVertex1->m_Y : pLineVertex2->m_Y;

            if (pVertex->m_Y > MinY && pVertex->m_Y < MaxY)
            {
                pVertex->m_P = CRenPar::InterpolateAll(pLineVertex1->m_P, pLineVertex2->m_P,
                                                       ABS(pVertex->m_Y - pLineVertex1->m_Y) / (float)(MaxY - MinY));
            }
        }
    }
    else if (pLineVertex1->m_Y == pLineVertex2->m_Y)
    {
        if (pVertex->m_Y == pLineVertex1->m_Y)
        {
            Int32 MinX = pLineVertex1->m_X < pLineVertex2->m_X ? pLineVertex1->m_X : pLineVertex2->m_X;
            Int32 MaxX = pLineVertex1->m_X > pLineVertex2->m_X ? pLineVertex1->m_X : pLineVertex2->m_X;

            if (pVertex->m_X > MinX && pVertex->m_X < MaxX)
            {
                pVertex->m_P = CRenPar::InterpolateAll(pLineVertex1->m_P, pLineVertex2->m_P,
                                                       ABS(pVertex->m_X - pLineVertex1->m_X) / (float)(MaxX - MinX));
            }
        }
    }
    else
    {
        Int32 MinY = pLineVertex1->m_Y < pLineVertex2->m_Y ? pLineVertex1->m_Y : pLineVertex2->m_Y;
        Int32 MaxY = pLineVertex1->m_Y > pLineVertex2->m_Y ? pLineVertex1->m_Y : pLineVertex2->m_Y;
        Int32 MinX = pLineVertex1->m_X < pLineVertex2->m_X ? pLineVertex1->m_X : pLineVertex2->m_X;
        Int32 MaxX = pLineVertex1->m_X > pLineVertex2->m_X ? pLineVertex1->m_X : pLineVertex2->m_X;

        if (pVertex->m_X > MinX && pVertex->m_X < MaxX && pVertex->m_Y > MinY && pVertex->m_Y < MaxY)
        {
            if ((pVertex->m_Y - pLineVertex1->m_Y) * (pLineVertex2->m_X - pLineVertex1->m_X) ==
                (pVertex->m_X - pLineVertex1->m_X) * (pLineVertex2->m_Y - pLineVertex1->m_Y))
            {
                pVertex->m_P = CRenPar::InterpolateAll(pLineVertex1->m_P, pLineVertex2->m_P,
                                                       ABS(pVertex->m_X - pLineVertex1->m_X) / (float)(MaxX - MinX));
            }
        }
    }

    *pTotalChange += ABS(OldVal1 - pVertex->m_P.m_BigWaves) + ABS(OldVal2 - pVertex->m_P.m_SmallWaves);
}

void CWaterLevel::AddToQuadsAndTrianglesList(Int32 BlockX, Int32 BlockY, Int32 Element, UInt32 Type)
{
    if ((m_QuadsAndTrianglesInEachBlock[BlockX][BlockY] >> 14) == QUADSTRIS_EMPTY)
    {
        m_QuadsAndTrianglesInEachBlock[BlockX][BlockY] = Element | (Type << 14);
    }
    else if ((m_QuadsAndTrianglesInEachBlock[BlockX][BlockY] >> 14) == QUADSTRIS_TRI ||
             (m_QuadsAndTrianglesInEachBlock[BlockX][BlockY] >> 14) == QUADSTRIS_QUAD)
    {
        m_QuadsAndTrianglesList[m_ElementsOnQuadsAndTrianglesList] = m_QuadsAndTrianglesInEachBlock[BlockX][BlockY];
        m_QuadsAndTrianglesList[m_ElementsOnQuadsAndTrianglesList + 1] = Element | (Type << 14);
        m_QuadsAndTrianglesList[m_ElementsOnQuadsAndTrianglesList + 2] = 0;
        m_QuadsAndTrianglesInEachBlock[BlockX][BlockY] = m_ElementsOnQuadsAndTrianglesList | (QUADSTRIS_INDEX << 14);
        m_ElementsOnQuadsAndTrianglesList += 3;
    }
    else
    {
        m_QuadsAndTrianglesList[m_ElementsOnQuadsAndTrianglesList - 1] = Element | (Type << 14);
        m_QuadsAndTrianglesList[m_ElementsOnQuadsAndTrianglesList] = 0;
        m_ElementsOnQuadsAndTrianglesList++;
    }
}

void CWaterLevel::MarkQuadsAndPolysToBeRendered(Int32 BlockX, Int32 BlockY, bool bInInterior)
{
    UInt16 Value = m_QuadsAndTrianglesInEachBlock[BlockX][BlockY];
    Int32 Index;
    bool bWaterInInterior;

    switch (Value >> 14)
    {
    case QUADSTRIS_EMPTY:
        return;
    case QUADSTRIS_QUAD:
        if (!m_aQuads[Value & 0x3fff].bInvisible)
        {
            bWaterInInterior = m_aVertices[m_aQuads[Value & 0x3fff].Index1].m_P.m_Z > 950.0f;
            if (bInInterior == bWaterInInterior)
            {
                m_aQuads[Value & 0x3fff].bToBeRendered = true;
            }
        }
        return;
    case QUADSTRIS_TRI:
        if (!m_aTriangles[Value & 0x3fff].bInvisible)
        {
            bWaterInInterior = m_aVertices[m_aTriangles[Value & 0x3fff].Index1].m_P.m_Z > 950.0f;
            if (bInInterior == bWaterInInterior)
            {
                m_aTriangles[Value & 0x3fff].bToBeRendered = true;
            }
        }
        return;
    case QUADSTRIS_INDEX:
        Index = Value & 0x3fff;
        break;
    }

    while (m_QuadsAndTrianglesList[Index] >> 14)
    {
        Value = m_QuadsAndTrianglesList[Index];
        switch (Value >> 14)
        {
        case QUADSTRIS_QUAD:
            if (!m_aQuads[Value & 0x3fff].bInvisible)
            {
                bWaterInInterior = m_aVertices[m_aQuads[Value & 0x3fff].Index1].m_P.m_Z > 950.0f;
                if (bInInterior == bWaterInInterior)
                {
                    m_aQuads[Value & 0x3fff].bToBeRendered = true;
                }
            }
            break;
        case QUADSTRIS_TRI:
            if (!m_aTriangles[Value & 0x3fff].bInvisible)
            {
                bWaterInInterior = m_aVertices[m_aTriangles[Value & 0x3fff].Index1].m_P.m_Z > 950.0f;
                if (bInInterior == bWaterInInterior)
                {
                    m_aTriangles[Value & 0x3fff].bToBeRendered = true;
                }
            }
            break;
        }
        Index++;
    }
}

void CWaterLevel::Shutdown()
{
    if (gpWaterTex)
    {
        RwTextureDestroy(gpWaterTex);
        gpWaterTex = NULL;
    }

    if (gpSeaBedTex)
    {
        RwTextureDestroy(gpSeaBedTex);
        gpSeaBedTex = NULL;
    }

    if (gpWaterWakeTex)
    {
        RwTextureDestroy(gpWaterWakeTex);
        gpWaterWakeTex = NULL;
    }
}

Int32 CWaterLevel::AddWaterLevelVertex(Int32 X, Int32 Y, CRenPar P)
{
    if (X <= -3000.0f)
    {
        X = -3000;
        P.SetOutSideWorldValues();
    }
    if (X >= 3000.0f)
    {
        X = 3000;
        P.SetOutSideWorldValues();
    }
    if (Y <= -3000.0f)
    {
        Y = -3000;
        P.SetOutSideWorldValues();
    }
    if (Y >= 3000.0f)
    {
        Y = 3000;
        P.SetOutSideWorldValues();
    }

    for (Int32 C = 0; C < m_nNumOfWaterVertices; C++)
    {
        if (m_aVertices[C].m_X == X && m_aVertices[C].m_Y == Y && m_aVertices[C].m_P.m_Z == P.m_Z)
        {
            return C;
        }
    }

    m_aVertices[m_nNumOfWaterVertices].m_X = X;
    m_aVertices[m_nNumOfWaterVertices].m_Y = Y;
    m_aVertices[m_nNumOfWaterVertices].m_P = P;
    m_nNumOfWaterVertices++;

    return m_nNumOfWaterVertices - 1;
}

bool CWaterLevel::TestQuadToGetWaterLevel(CWaterQuad *pQuad, float x, float y, float z, float *pWaterZ,
                                          float *pBigWaves, float *pSmallWaves)
{
    if (x >= m_aVertices[pQuad->Index1].m_X && x <= m_aVertices[pQuad->Index2].m_X &&
        y >= m_aVertices[pQuad->Index1].m_Y && y <= m_aVertices[pQuad->Index3].m_Y)
    {
        float AlongX =
            (x - m_aVertices[pQuad->Index1].m_X) / (m_aVertices[pQuad->Index2].m_X - m_aVertices[pQuad->Index1].m_X);
        float AlongY =
            (y - m_aVertices[pQuad->Index1].m_Y) / (m_aVertices[pQuad->Index3].m_Y - m_aVertices[pQuad->Index1].m_Y);

        if (AlongX + AlongY <= 1.0f)
        {
            *pWaterZ = m_aVertices[pQuad->Index1].m_P.m_Z +
                       AlongX * (m_aVertices[pQuad->Index2].m_P.m_Z - m_aVertices[pQuad->Index1].m_P.m_Z) +
                       AlongY * (m_aVertices[pQuad->Index3].m_P.m_Z - m_aVertices[pQuad->Index1].m_P.m_Z);

            if (pBigWaves)
            {
                *pBigWaves =
                    m_aVertices[pQuad->Index1].m_P.GetBigWaves() +
                    AlongX *
                        (m_aVertices[pQuad->Index2].m_P.GetBigWaves() - m_aVertices[pQuad->Index1].m_P.GetBigWaves()) +
                    AlongY *
                        (m_aVertices[pQuad->Index3].m_P.GetBigWaves() - m_aVertices[pQuad->Index1].m_P.GetBigWaves());
                *pSmallWaves = m_aVertices[pQuad->Index1].m_P.GetSmallWaves() +
                               AlongX * (m_aVertices[pQuad->Index2].m_P.GetSmallWaves() -
                                         m_aVertices[pQuad->Index1].m_P.GetSmallWaves()) +
                               AlongY * (m_aVertices[pQuad->Index3].m_P.GetSmallWaves() -
                                         m_aVertices[pQuad->Index1].m_P.GetSmallWaves());
                if (*pWaterZ - 6.0f > z && pQuad->bLimitedDepth)
                    return false;
                if (*pWaterZ + 20.0f < z)
                    return false;
            }
        }
        else
        {
            *pWaterZ = m_aVertices[pQuad->Index4].m_P.m_Z +
                       (m_aVertices[pQuad->Index3].m_P.m_Z - m_aVertices[pQuad->Index4].m_P.m_Z) * (1.0f - AlongX) +
                       (m_aVertices[pQuad->Index2].m_P.m_Z - m_aVertices[pQuad->Index4].m_P.m_Z) * (1.0f - AlongY);

            if (pBigWaves)
            {
                *pBigWaves =
                    m_aVertices[pQuad->Index4].m_P.GetBigWaves() +
                    (1.0f - AlongX) *
                        (m_aVertices[pQuad->Index3].m_P.GetBigWaves() - m_aVertices[pQuad->Index4].m_P.GetBigWaves()) +
                    (1.0f - AlongY) *
                        (m_aVertices[pQuad->Index2].m_P.GetBigWaves() - m_aVertices[pQuad->Index4].m_P.GetBigWaves());
                *pSmallWaves = m_aVertices[pQuad->Index4].m_P.GetSmallWaves() +
                               (1.0f - AlongX) * (m_aVertices[pQuad->Index3].m_P.GetSmallWaves() -
                                                  m_aVertices[pQuad->Index4].m_P.GetSmallWaves()) +
                               (1.0f - AlongY) * (m_aVertices[pQuad->Index2].m_P.GetSmallWaves() -
                                                  m_aVertices[pQuad->Index4].m_P.GetSmallWaves());
                if (*pWaterZ - 6.0f > z && pQuad->bLimitedDepth)
                    return false;
                if (*pWaterZ + 20.0f < z)
                    return false;
            }
        }
        return true;
    }

    return false;
}

bool CWaterLevel::TestTriangleToGetWaterLevel(CWaterTriangle *pTriangle, float x, float y, float z, float *pWaterZ,
                                              float *pBigWaves, float *pSmallWaves)
{
    float MinY, MaxY;

    if (x >= m_aVertices[pTriangle->Index1].m_X && x <= m_aVertices[pTriangle->Index2].m_X)
    {
        if (m_aVertices[pTriangle->Index1].m_Y < m_aVertices[pTriangle->Index3].m_Y)
        {
            MinY = m_aVertices[pTriangle->Index1].m_Y;
            MaxY = m_aVertices[pTriangle->Index3].m_Y;
        }
        else
        {
            MinY = m_aVertices[pTriangle->Index3].m_Y;
            MaxY = m_aVertices[pTriangle->Index1].m_Y;
        }

        if (y >= MinY && y <= MaxY)
        {
            float AlongX = (x - m_aVertices[pTriangle->Index1].m_X) /
                           (m_aVertices[pTriangle->Index2].m_X - m_aVertices[pTriangle->Index1].m_X);
            float AlongY = (y - m_aVertices[pTriangle->Index1].m_Y) /
                           (m_aVertices[pTriangle->Index3].m_Y - m_aVertices[pTriangle->Index1].m_Y);

            if (m_aVertices[pTriangle->Index1].m_X == m_aVertices[pTriangle->Index3].m_X)
            {
                if (AlongX + AlongY <= 1.0f)
                {
                    *pWaterZ =
                        m_aVertices[pTriangle->Index1].m_P.m_Z +
                        AlongX * (m_aVertices[pTriangle->Index2].m_P.m_Z - m_aVertices[pTriangle->Index1].m_P.m_Z) +
                        AlongY * (m_aVertices[pTriangle->Index3].m_P.m_Z - m_aVertices[pTriangle->Index1].m_P.m_Z);

                    if (pBigWaves)
                    {
                        *pBigWaves = m_aVertices[pTriangle->Index1].m_P.GetBigWaves() +
                                     AlongX * (m_aVertices[pTriangle->Index2].m_P.GetBigWaves() -
                                               m_aVertices[pTriangle->Index1].m_P.GetBigWaves()) +
                                     AlongY * (m_aVertices[pTriangle->Index3].m_P.GetBigWaves() -
                                               m_aVertices[pTriangle->Index1].m_P.GetBigWaves());
                        *pSmallWaves = m_aVertices[pTriangle->Index1].m_P.GetSmallWaves() +
                                       AlongX * (m_aVertices[pTriangle->Index2].m_P.GetSmallWaves() -
                                                 m_aVertices[pTriangle->Index1].m_P.GetSmallWaves()) +
                                       AlongY * (m_aVertices[pTriangle->Index3].m_P.GetSmallWaves() -
                                                 m_aVertices[pTriangle->Index1].m_P.GetSmallWaves());
                    }
                }
                else
                {
                    return false;
                }
            }
            else
            {
                if (AlongX >= AlongY)
                {
                    // FAKEMATCH (#ISSUE_TRI): only a local for 1 - AlongX in the height (not in the waves) puts the
                    // AlongY term first, as the original does
                    float OneMinusAlongX = 1.0f - AlongX;
                    *pWaterZ =
                        m_aVertices[pTriangle->Index2].m_P.m_Z +
                        OneMinusAlongX *
                            (m_aVertices[pTriangle->Index1].m_P.m_Z - m_aVertices[pTriangle->Index2].m_P.m_Z) +
                        AlongY * (m_aVertices[pTriangle->Index3].m_P.m_Z - m_aVertices[pTriangle->Index2].m_P.m_Z);

                    if (pBigWaves)
                    {
                        *pBigWaves = m_aVertices[pTriangle->Index2].m_P.GetBigWaves() +
                                     (1.0f - AlongX) * (m_aVertices[pTriangle->Index1].m_P.GetBigWaves() -
                                                        m_aVertices[pTriangle->Index2].m_P.GetBigWaves()) +
                                     AlongY * (m_aVertices[pTriangle->Index3].m_P.GetBigWaves() -
                                               m_aVertices[pTriangle->Index2].m_P.GetBigWaves());
                        *pSmallWaves = m_aVertices[pTriangle->Index2].m_P.GetSmallWaves() +
                                       (1.0f - AlongX) * (m_aVertices[pTriangle->Index1].m_P.GetSmallWaves() -
                                                          m_aVertices[pTriangle->Index2].m_P.GetSmallWaves()) +
                                       AlongY * (m_aVertices[pTriangle->Index3].m_P.GetSmallWaves() -
                                                 m_aVertices[pTriangle->Index2].m_P.GetSmallWaves());
                    }
                }
                else
                {
                    return false;
                }
            }

            if (*pWaterZ - 6.0f > z && pTriangle->bLimitedDepth)
                return false;
            if (*pWaterZ + 20.0f < z)
                return false;
            return true;
        }
    }

    return false;
}

bool CWaterLevel::TestLineAgainstWater(CVector StartCoors, CVector EndCoors, CVector *pPenetrationPoint)
{
    CVector MinCoors(CMaths::Min(StartCoors.x, EndCoors.x), CMaths::Min(StartCoors.y, EndCoors.y),
                     CMaths::Min(StartCoors.z, EndCoors.z));
    CVector MaxCoors(CMaths::Max(StartCoors.x, EndCoors.x), CMaths::Max(StartCoors.y, EndCoors.y),
                     CMaths::Max(StartCoors.z, EndCoors.z));

    Int32 BlockMinX = MinCoors.x / 500.0f + 6.0f;
    Int32 BlockMinY = MinCoors.y / 500.0f + 6.0f;
    Int32 BlockMaxX = MaxCoors.x / 500.0f + 6.0f;
    Int32 BlockMaxY = MaxCoors.y / 500.0f + 6.0f;

    for (Int32 BlockX = BlockMinX; BlockX <= BlockMaxX; BlockX++)
    {
        for (Int32 BlockY = BlockMinY; BlockY <= BlockMaxY; BlockY++)
        {
            if (BlockX < 0 || BlockX >= 12 || BlockY < 0 || BlockY >= 12)
            {
                if (MinCoors.z < 0.0f && MaxCoors.z > 0.0f)
                {
                    *pPenetrationPoint =
                        StartCoors + fabsf(StartCoors.z) / (MaxCoors.z - MinCoors.z) * (EndCoors - StartCoors);
                    if (BlockX == (Int32)(pPenetrationPoint->x / 500.0f + 6.0f) &&
                        BlockY == (Int32)(pPenetrationPoint->y / 500.0f + 6.0f))
                    {
                        return true;
                    }
                }
            }
            else
            {
                UInt16 Value = m_QuadsAndTrianglesInEachBlock[BlockX][BlockY];
                Int32 Index = -1;

                switch (Value >> 14)
                {
                case QUADSTRIS_EMPTY:
                    break;
                case QUADSTRIS_QUAD:
                {
                    CWaterQuad *pQ = &m_aQuads[Value & 0x3fff];
                    if (StartCoors.z * EndCoors.z < 0.0f)
                    {
                        *pPenetrationPoint = StartCoors + fabsf(StartCoors.z) / (MaxCoors.z - MinCoors.z) * (EndCoors - StartCoors);
                        if (pPenetrationPoint->x >= m_aVertices[pQ->Index1].m_X &&
                            pPenetrationPoint->x <= m_aVertices[pQ->Index2].m_X &&
                            pPenetrationPoint->y >= m_aVertices[pQ->Index1].m_Y &&
                            pPenetrationPoint->y <= m_aVertices[pQ->Index3].m_Y)
                        {
                            return true;
                        }
                    }
                    break;
                }
                case QUADSTRIS_INDEX:
                    Index = Value & 0x3fff;
                    break;
                }

                if (Index >= 0)
                {
                    while ((m_QuadsAndTrianglesList[Index] >> 14) != QUADSTRIS_EMPTY)
                    {
                        switch (m_QuadsAndTrianglesList[Index] >> 14)
                        {
                        case QUADSTRIS_QUAD:
                        {
                            CWaterQuad *pQ = &m_aQuads[m_QuadsAndTrianglesList[Index] & 0x3fff];
                            if (StartCoors.z * EndCoors.z < 0.0f)
                            {
                                *pPenetrationPoint = StartCoors + (EndCoors - StartCoors) * (fabsf(StartCoors.z) / (MaxCoors.z - MinCoors.z));
                                if (pPenetrationPoint->x >= m_aVertices[pQ->Index1].m_X &&
                                    pPenetrationPoint->x <= m_aVertices[pQ->Index2].m_X &&
                                    pPenetrationPoint->y >= m_aVertices[pQ->Index1].m_Y &&
                                    pPenetrationPoint->y <= m_aVertices[pQ->Index3].m_Y)
                                {
                                    return true;
                                }
                            }
                            break;
                        }
                        }
                        Index++;
                    }
                }
            }
        }
    }

    return false;
}

bool IsOnScreen(const CVector &In, float Radius, bool ClipFarPlane)
{
    float nearClip = RwCameraGetNearClipPlane(Scene.camera);
    float farClip = RwCameraGetFarClipPlane(Scene.camera);
    RwMatrix *camMatrix = &Scene.camera->viewMatrix;

    CVector vecResult;

    {
        CMatrix mat(camMatrix, false);
        vecResult = mat * In;
    }

    if (vecResult.z > nearClip - Radius && (vecResult.z < farClip || !ClipFarPlane))
        return true;

    return false;
}
