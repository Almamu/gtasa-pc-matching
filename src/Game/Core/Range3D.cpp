// Nothing calls these: they sit between Range2D.cpp's code and Renderer.cpp's, where Android's file order puts this file
// As Android's, but with ABS where Android has fabsf: the ranges are worked out with fcom and fchs, not fabs
#include "Range3D.h"
#include "Debug.h"
#include "../Maths/Maths.h"
#include <stdlib.h>

CRange3D::CRange3D(CVector vecTopLeft, CVector vecBotRight)
{
    m_vecTopLeft = vecTopLeft;
    m_vecBotRight = vecBotRight;
}

bool CRange3D::IsInRange(CVector vecCoord)
{
    if (vecCoord.x > m_vecTopLeft.x && vecCoord.x < m_vecBotRight.x && vecCoord.y > m_vecTopLeft.y &&
        vecCoord.y < m_vecBotRight.y && vecCoord.z > m_vecTopLeft.z && vecCoord.z < m_vecBotRight.z)
        return true;
    return false;
}

CVector CRange3D::GetRandomPointInRange()
{
    int32 nRandomRangeX, nRandomRangeY, nRandomRangeZ;

    nRandomRangeX = (int32)ABS(m_vecBotRight.x - m_vecTopLeft.x);
    nRandomRangeY = (int32)ABS(m_vecBotRight.y - m_vecTopLeft.y);
    nRandomRangeZ = (int32)ABS(m_vecBotRight.z - m_vecTopLeft.z);

    CVector vecRandomPoint;

    vecRandomPoint.x = m_vecTopLeft.x + rand() % nRandomRangeX;
    vecRandomPoint.y = m_vecTopLeft.y + rand() % nRandomRangeY;
    vecRandomPoint.z = m_vecTopLeft.z + rand() % nRandomRangeZ;

    return vecRandomPoint;
}

// A stand-in on class K's footing (#3296, 2026-11-20: dead code the PC binary proves was there, where mobile compiled
// it out), as ColAccel.cpp's `if (0)` is: the body compiles to a bare `ret 4`, but the original's copy (5530e0) comes
// out after GetRandomPointInRange, in cl's second pass, so its body used a header inline the unit's late batch holds.
// CVector's constructor does; floats alone, the corners themselves or no body put it in the first pass, ahead of the
// constructor. libGTASA has no rows between its line 74 and the closing brace at 90, so clang compiled it out too,
// with no locals left in its DWARF. The edge drawing and the `if (0)` are guesses at the text and at what removed it.
void CRange3D::DebugShowRange(int32 nColour)
{
    if (0)
    {
        CDebug::DebugLine3D(CVector(m_vecTopLeft.x, m_vecTopLeft.y, m_vecTopLeft.z),
                            CVector(m_vecBotRight.x, m_vecTopLeft.y, m_vecTopLeft.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecBotRight.x, m_vecTopLeft.y, m_vecTopLeft.z),
                            CVector(m_vecBotRight.x, m_vecBotRight.y, m_vecTopLeft.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecBotRight.x, m_vecBotRight.y, m_vecTopLeft.z),
                            CVector(m_vecTopLeft.x, m_vecBotRight.y, m_vecTopLeft.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecTopLeft.x, m_vecBotRight.y, m_vecTopLeft.z),
                            CVector(m_vecTopLeft.x, m_vecTopLeft.y, m_vecTopLeft.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecTopLeft.x, m_vecTopLeft.y, m_vecBotRight.z),
                            CVector(m_vecBotRight.x, m_vecTopLeft.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecBotRight.x, m_vecTopLeft.y, m_vecBotRight.z),
                            CVector(m_vecBotRight.x, m_vecBotRight.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecBotRight.x, m_vecBotRight.y, m_vecBotRight.z),
                            CVector(m_vecTopLeft.x, m_vecBotRight.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecTopLeft.x, m_vecBotRight.y, m_vecBotRight.z),
                            CVector(m_vecTopLeft.x, m_vecTopLeft.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecTopLeft.x, m_vecTopLeft.y, m_vecTopLeft.z),
                            CVector(m_vecTopLeft.x, m_vecTopLeft.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecBotRight.x, m_vecTopLeft.y, m_vecTopLeft.z),
                            CVector(m_vecBotRight.x, m_vecTopLeft.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecBotRight.x, m_vecBotRight.y, m_vecTopLeft.z),
                            CVector(m_vecBotRight.x, m_vecBotRight.y, m_vecBotRight.z), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vecTopLeft.x, m_vecBotRight.y, m_vecTopLeft.z),
                            CVector(m_vecTopLeft.x, m_vecBotRight.y, m_vecBotRight.z), nColour, nColour);
    }
}
