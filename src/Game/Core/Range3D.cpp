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

// The body compiles to a bare `ret 4`, but the original's copy (5530e0) comes out after GetRandomPointInRange, in cl's
// second pass, so its body used a header inline the unit's late batch holds. CVector's constructor does; floats alone,
// the corners themselves or no body put it in the first pass, ahead of the constructor. libGTASA has no rows between
// its line 74 and the closing brace at 90 (a lone `bx lr`) and no locals in its DWARF, but its parameter is a colour
// (nColour), and lines 76-89 leave room for fourteen: the box's twelve edges in three groups of four (top, bottom,
// uprights) with a blank line between, one call to a line drawer that compiles to nothing a line (CDebug::DebugLine3D's
// empty inline body, Debug.h), and no `if` around them
void CRange3D::DebugShowRange(int32 nColour)
{
    // FAKEMATCH (#4216): DebugLine3D's empty body (Debug.h) and the edges' text are inferred; the PC binary shows no
    // code of them, and the bytes are the same without them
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
