// Nothing calls these: they sit between QuadTree.cpp's code and Range3D.cpp's, where Android's file order puts this file
// As Android's, but with ABS where Android has fabsf: the ranges are worked out with fcom and fchs, not fabs
#include "Range2D.h"
#include "Debug.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector.h"
#include <stdlib.h>

CRange2D::CRange2D(CVector2D vec2DTopLeft, CVector2D vec2DBotRight)
{
    m_vec2DTopLeft = vec2DTopLeft;
    m_vec2DBotRight = vec2DBotRight;
}

CRange2D::~CRange2D()
{
}

bool CRange2D::IsInRange(CVector2D vec2DCoord)
{
    if (vec2DCoord.x > m_vec2DTopLeft.x && vec2DCoord.x < m_vec2DBotRight.x && vec2DCoord.y > m_vec2DTopLeft.y &&
        vec2DCoord.y < m_vec2DBotRight.y)
        return true;
    return false;
}

CVector2D CRange2D::GetRandomPointInRange()
{
    int32 nRandomRangeX, nRandomRangeY;

    nRandomRangeX = (int32)ABS(m_vec2DBotRight.x - m_vec2DTopLeft.x);
    nRandomRangeY = (int32)ABS(m_vec2DBotRight.y - m_vec2DTopLeft.y);

    CVector2D vec2DRandomPoint;

    vec2DRandomPoint.x = m_vec2DTopLeft.x + rand() % nRandomRangeX;
    vec2DRandomPoint.y = m_vec2DTopLeft.y + rand() % nRandomRangeY;

    return vec2DRandomPoint;
}

// A stand-in on class K's footing (#3296, 2026-11-20: dead code the PC binary proves was there, where mobile compiled
// it out), as ColAccel.cpp's `if (0)` is: the body compiles to a bare `ret 8`, but the original's copy (552f70) comes
// out after GetRandomPointInRange, in cl's second pass, so its body used a header inline the unit's late batch holds.
// CVector's constructor does; floats alone or no body put it in the first pass, ahead of the constructor. libGTASA
// has no rows between its line 84 and the closing brace at 90, so clang compiled it out too, with no locals left in
// its DWARF. The edge drawing and the `if (0)` are guesses at the text and at what removed it.
void CRange2D::DebugShowRange(float fRangeZ, int32 nColour)
{
    if (0)
    {
        CDebug::DebugLine3D(CVector(m_vec2DTopLeft.x, m_vec2DTopLeft.y, fRangeZ),
                            CVector(m_vec2DBotRight.x, m_vec2DTopLeft.y, fRangeZ), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vec2DBotRight.x, m_vec2DTopLeft.y, fRangeZ),
                            CVector(m_vec2DBotRight.x, m_vec2DBotRight.y, fRangeZ), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vec2DBotRight.x, m_vec2DBotRight.y, fRangeZ),
                            CVector(m_vec2DTopLeft.x, m_vec2DBotRight.y, fRangeZ), nColour, nColour);
        CDebug::DebugLine3D(CVector(m_vec2DTopLeft.x, m_vec2DBotRight.y, fRangeZ),
                            CVector(m_vec2DTopLeft.x, m_vec2DTopLeft.y, fRangeZ), nColour, nColour);
    }
}
