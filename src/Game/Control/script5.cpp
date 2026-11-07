#include "script.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Renderer/Shadows.h"
#include "../RwStuff/handy.h"
#include "../Text/messages.h"

// AndOrState: 0 for a single condition; 1-8 while an AND of conditions runs (counting down the ones left),
// 21-28 while an OR does (the last one, 21, ends it)
void CRunningScript::UpdateCompareFlag(Bool8 LatestResult)
{
    Bool8 UseResult;

    if (NotForLatestExpression)
        UseResult = (LatestResult == FALSE);
    else
        UseResult = LatestResult;

    if (AndOrState == 0)
    {
        CmpFlag = UseResult;
    }
    else if (AndOrState >= 1 && AndOrState <= 8)
    {
        CmpFlag &= UseResult;

        if (AndOrState == 1)
            AndOrState = 0;
        else
            AndOrState--;
    }
    else if (AndOrState >= 21 && AndOrState <= 28)
    {
        CmpFlag |= UseResult;

        if (AndOrState == 21)
            AndOrState = 0;
        else
            AndOrState--;
    }
}

// PC's has no AllowMissionReplay test
void CRunningScript::DoDeatharrestCheck()
{
    if (DeatharrestCheckEnabled && CTheScripts::OnAMissionFlag &&
        *(Int32 *)&CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag] == 1)
    {
        if (CWorld::Players[CWorld::PlayerInFocus].IsRestartingAfterDeath() ||
            CWorld::Players[CWorld::PlayerInFocus].IsRestartingAfterArrest())
        {
            // return to where the outermost gosub was called from, and leave the mission
            while (StackDepth > 1)
                StackDepth--;

            StackDepth--;
            PCPointer = PCStack[StackDepth];

            CMessages::ClearSmallMessagesOnly();

            *(Int32 *)&CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag] = 0;

            DoneDeatharrest = TRUE;

            ActivateTime = 0;
        }
    }
}

Int16 CRunningScript::GetPadState(UInt16 PadNumber, UInt16 ButtonNumber)
{
    CPad *pPad = CPad::GetPad(PadNumber);

    switch (ButtonNumber)
    {
    case 0:
        return pPad->GetLeftStickX();
    case 1:
        return pPad->GetLeftStickY();
    case 2:
        return pPad->GetRightStickX();
    case 3:
        return pPad->GetRightStickY();
    case 4:
        return pPad->GetLeftShoulder1();
    case 5:
        return pPad->GetLeftShoulder2();
    case 6:
        return pPad->GetRightShoulder1();
    case 7:
        return pPad->GetRightShoulder2();
    case 8:
        return pPad->GetDPadUp();
    case 9:
        return pPad->GetDPadDown();
    case 10:
        return pPad->GetDPadLeft();
    case 11:
        return pPad->GetDPadRight();
    case 12:
        return pPad->GetStart();
    case 13:
        return pPad->GetSelect();
    case 14:
        return pPad->GetButtonSquare();
    case 15:
        return pPad->GetButtonTriangle();
    case 16:
        return pPad->GetButtonCross();
    case 17:
        return pPad->GetButtonCircle();
    case 18:
        return pPad->GetShockButtonL();
    case 19:
        return pPad->GetShockButtonR();
    }

    return 0;
}

void CTheScripts::ScriptDebugCircle2D(float x, float y, float radiusX, float radiusY, int32 color)
{
    float x1, y1, x2, y2;
    Int16 DarkLine;

    RwIm2DVertex vertexbuffer[2];

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void *)NULL);

    DarkLine = (CTimer::GetTimeInMilliseconds() / 64) % 16;

    for (int32 i = 0; i < 16; i++)
    {
        x1 = CMaths::Sin(i * (TWOPI / 16.0f)) * radiusX + x;
        y1 = CMaths::Cos(i * (TWOPI / 16.0f)) * radiusY + y;
        x2 = CMaths::Sin((i + 1) * (TWOPI / 16.0f)) * radiusX + x;
        y2 = CMaths::Cos((i + 1) * (TWOPI / 16.0f)) * radiusY + y;
        RwIm2DVertexSetScreenX(&vertexbuffer[0], x1);
        RwIm2DVertexSetScreenY(&vertexbuffer[0], y1);
        RwIm2DVertexSetScreenX(&vertexbuffer[1], x2);
        RwIm2DVertexSetScreenY(&vertexbuffer[1], y2);
        if (DarkLine == i)
        {
            RwIm2DVertexSetIntRGBA(&vertexbuffer[0], ((color >> 24) & 0xff) * 3 / 4, ((color >> 16) & 0xff) * 3 / 4,
                                   ((color >> 8) & 0xff) * 3 / 4, (color & 0xff) * 3 / 4);
            RwIm2DVertexSetIntRGBA(&vertexbuffer[1], ((color >> 24) & 0xff) * 3 / 4, ((color >> 16) & 0xff) * 3 / 4,
                                   ((color >> 8) & 0xff) * 3 / 4, (color & 0xff) * 3 / 4);
        }
        else
        {
            RwIm2DVertexSetIntRGBA(&vertexbuffer[0], (color >> 24) & 0xff, (color >> 16) & 0xff, (color >> 8) & 0xff,
                                   color & 0xff);
            RwIm2DVertexSetIntRGBA(&vertexbuffer[1], (color >> 24) & 0xff, (color >> 16) & 0xff, (color >> 8) & 0xff,
                                   color & 0xff);
        }

        RwIm2DRenderLine_BUGFIX(vertexbuffer, 2, 0, 1);
    }

    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
}

void CTheScripts::ScriptDebugLine3D(float x1, float y1, float z1, float x2, float y2, float z2, UInt32 Colour1,
                                    UInt32 Colour2)
{
}

void CTheScripts::RenderTheScriptDebugLines()
{
}

void CTheScripts::HighlightImportantArea(UInt32 AreaID, float X1, float Y1, float X2, float Y2, float CentreZ)
{
    float MinX, MaxX, MinY, MaxY;
    CVector Temp;

    MinX = X1;
    MaxX = X2;
    if (X1 > X2)
    {
        MinX = X2;
        MaxX = X1;
    }

    MinY = Y1;
    MaxY = Y2;
    if (Y1 > Y2)
    {
        MinY = Y2;
        MaxY = Y1;
    }

    Temp.x = (MinX + MaxX) * 0.5f;
    Temp.y = (MinY + MaxY) * 0.5f;

    if (CentreZ <= -100.0f)
        CentreZ = CWorld::FindGroundZForCoord(Temp.x, Temp.y) + 2.0f;
    Temp.z = CentreZ;

    CShadows::RenderIndicatorShadow(AreaID, SHAD_TYPE_ADDITIVE, NULL, &Temp, MaxX - Temp.x, 0.0f, 0.0f, Temp.y - MaxY,
                                    0);
}
