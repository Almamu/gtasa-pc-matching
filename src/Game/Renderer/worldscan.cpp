#include "worldscan.h"
// the original's file works out Camera.h's MIN_HORIZONTAL_ACCEL at startup (855550, #383)
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Maths/Maths.h"

Int32 NumExtraBlocks;
Int32 ExtraBlocksX[4];
Int32 ExtraBlocksY[4];

float CalcNewDeltaVal(RwV2d *pStartPoint, RwV2d *pEndPoint)
{
    return (pEndPoint->x - pStartPoint->x) / (pEndPoint->y - pStartPoint->y);
}

#ifdef NONMATCHING
// (tri5, 2026-11-13: source) The first difference is NumHullPoints' slot, but what's left is the shape of the do-while
// tests below (front end), not a back-end stage.
// Android's, and its shape, but for the first loop: the original copies the points down with C3 < NumPoints - 1 and
// only then decrements NumPoints (its loop bound NumPoints - 1 kept in edi and decremented with it, NumPoints stored back
// to its argument slot), where Android decrements first. That took it from 2284 bytes (0xae0) to 1764 (0xaf0 against
// the original's 0xb00), with the first 0x170 bytes matching, the convex hull's loops included.
// (na4, 2026-11-12) Left: the two edge-walking do-whiles' tests. The original works out both sides of the bitwise &
// (neg/sbb/inc for the ==, setl for ++count < NumHullPoints, then test), with ++count in place between the Floor calls;
// cl 13 turns this into two branches and moves the increment to the top of the loop. No change from: the two sides
// the other way round, count++ as a statement ahead of the test (1724 bytes, 0xae0), unbracketed, (Int32) or (bool8)
// casts of each side, !(a - b) for the ==, the result in a bool local; && gives 1331 bytes but 0xad0. The rest is
// stack slots and registers: NumHullPoints at esp+1c and lowest spilled to esp+34 in the original, tempLeftValue and
// tempRightValue at esp+0c and esp+10 the other way round
void CWorldScan::ScanWorld(RwV2d *Points, Int32 NumPoints, void (*HitFunc)(Int32, Int32))
{
    bool bFrustumPointAllreadyFound[5] = {false, false, false, false, false};
    Int32 C2, C3, C, NumHullPoints;
    RwV2d HullPoints[5];

    // remove points that are on top of each other
    for (C = 0; C < NumPoints - 1; C++)
    {
        for (C2 = C + 1; C2 < NumPoints; C2++)
        {
            if (Points[C].x == Points[C2].x && Points[C].y == Points[C2].y)
            {
                for (C3 = C2; C3 < NumPoints - 1; C3++)
                {
                    Points[C3].x = Points[C3 + 1].x;
                    Points[C3].y = Points[C3 + 1].y;
                }

                NumPoints--;
                C2--;
            }
        }
    }

    // find the convex hull, starting with the point with the smallest y
    Int32 CurrentIndex = 0;
    float SmallestY = Points[0].y;

    for (C = 1; C < NumPoints; C++)
    {
        if (Points[C].y < SmallestY)
        {
            SmallestY = Points[C].y;
            CurrentIndex = C;
        }
    }

    HullPoints[0].x = Points[CurrentIndex].x;
    HullPoints[0].y = Points[CurrentIndex].y;
    bFrustumPointAllreadyFound[CurrentIndex] = true;
    NumHullPoints = 1;

    float CurrentAngle = 0.0f;

    while (true)
    {
        float SmallestAngleDiff = 99999.9f;
        Int32 CandidateIndex;

        for (C = 0; C < NumPoints; C++)
        {
            if (C != CurrentIndex)
            {
                float Angle =
                    CGeneral::GetATanOfXY(Points[C].x - Points[CurrentIndex].x, Points[C].y - Points[CurrentIndex].y);
                float AngleDiff = Angle - CurrentAngle;
                while (AngleDiff < 0.0f)
                    AngleDiff += TWOPI;
                while (AngleDiff >= TWOPI)
                    AngleDiff -= TWOPI;
                if (AngleDiff < SmallestAngleDiff)
                {
                    SmallestAngleDiff = AngleDiff;
                    CandidateIndex = C;
                }
            }
        }

        if (bFrustumPointAllreadyFound[CandidateIndex])
            break;

        HullPoints[NumHullPoints].x = Points[CandidateIndex].x;
        HullPoints[NumHullPoints].y = Points[CandidateIndex].y;
        bFrustumPointAllreadyFound[CandidateIndex] = true;
        NumHullPoints++;
        CurrentAngle += SmallestAngleDiff;
        CurrentIndex = CandidateIndex;
    }

    if (NumHullPoints < 3)
        return;

    // scan the hull
    int32 lowest = 0, highest = 0;
    int32 left, right, nextLeft, nextRight;
    float lowestY = HullPoints[0].y;
    float highestY = HullPoints[0].y;
    int32 iLowestY, iHighestY;
    float leftDelta, rightDelta;
    float leftValue, rightValue;
    int32 tempLeftValue = 9999, tempRightValue = -9999;
    int32 count;
    float difference;
    int32 i;

    for (i = 1; i < NumHullPoints; i++)
    {
        if (HullPoints[i].y < lowestY)
        {
            lowest = i;
            lowestY = HullPoints[i].y;
        }
        else if (HullPoints[i].y > highestY)
        {
            highest = i;
            highestY = HullPoints[i].y;
        }
    }

    iLowestY = CMaths::Floor(lowestY);
    iHighestY = CMaths::Floor(highestY);

    nextLeft = lowest;
    count = 0;
    do
    {
        left = nextLeft;
        nextLeft = left - 1;
        if (nextLeft < 0)
            nextLeft = NumHullPoints - 1;
        if (HullPoints[left].x < tempLeftValue)
            tempLeftValue = CMaths::Floor(HullPoints[left].x);
        // A bitwise & in the original: count's increment is unconditional (the DWARF has count as the constant 0,
        // its increment folded into the loop test) and the count test is the first branch.
    } while (((int32)CMaths::Floor(HullPoints[left].y) == (int32)CMaths::Floor(HullPoints[nextLeft].y)) &
             (++count < NumHullPoints));

    nextRight = lowest;
    count = 0;
    do
    {
        right = nextRight;
        nextRight = right + 1;
        if (nextRight == NumHullPoints)
            nextRight = 0;
        if (HullPoints[right].x > tempRightValue)
            tempRightValue = CMaths::Floor(HullPoints[right].x);
    } while (((int32)CMaths::Floor(HullPoints[right].y) == (int32)CMaths::Floor(HullPoints[nextRight].y)) &
             (++count < NumHullPoints));

    difference = CMaths::Ceil(HullPoints[right].y) - HullPoints[right].y;
    rightValue = HullPoints[right].x;
    rightDelta = CalcNewDeltaVal(&HullPoints[right], &HullPoints[nextRight]);
    rightValue += difference * rightDelta;
    difference = CMaths::Ceil(HullPoints[left].y) - HullPoints[left].y;
    leftValue = HullPoints[left].x;
    leftDelta = CalcNewDeltaVal(&HullPoints[left], &HullPoints[nextLeft]);
    leftValue += difference * leftDelta;

    if (iLowestY != iHighestY)
    {
        if (leftDelta < 0.0f)
            tempLeftValue = MIN((int32)CMaths::Floor(leftValue), tempLeftValue);
        if (rightDelta >= 0.0f)
            tempRightValue = MAX((int32)CMaths::Floor(rightValue), tempRightValue);
    }

    i = iLowestY;
    while (i <= iHighestY)
    {
        for (C = tempLeftValue; C <= tempRightValue; C++)
        {
            HitFunc(C, i);

            for (Int32 Ex = 0; Ex < NumExtraBlocks; Ex++)
            {
                if (C == ExtraBlocksX[Ex] && i == ExtraBlocksY[Ex])
                {
                    for (Int32 R = Ex; R < NumExtraBlocks - 1; R++)
                    {
                        ExtraBlocksX[R] = ExtraBlocksX[R + 1];
                        ExtraBlocksY[R] = ExtraBlocksY[R + 1];
                    }
                    NumExtraBlocks--;
                    Ex = 4;
                }
            }
        }

        rightValue += rightDelta;
        leftValue += leftDelta;
        i++;

        if (i == (int32)CMaths::Floor(HullPoints[nextLeft].y))
        {
            if (i == iHighestY)
            {
                if (leftDelta < 0.0f)
                {
                    do
                    {
                        tempLeftValue = CMaths::Floor(HullPoints[nextLeft].x);
                        left = nextLeft;
                        nextLeft = left - 1;
                        if (nextLeft < 0)
                            nextLeft = NumHullPoints - 1;
                    } while (tempLeftValue > (int32)CMaths::Floor(HullPoints[nextLeft].x));
                }
                else
                {
                    tempLeftValue = CMaths::Floor(leftValue - leftDelta);
                }
            }
            else
            {
                if (leftDelta < 0.0f)
                    tempLeftValue = CMaths::Floor(HullPoints[nextLeft].x);
                else
                    tempLeftValue = CMaths::Floor(leftValue - leftDelta);

                do
                {
                    left = nextLeft;
                    nextLeft = left - 1;
                    if (nextLeft < 0)
                        nextLeft = NumHullPoints - 1;
                    tempLeftValue = MIN((int32)CMaths::Floor(HullPoints[left].x), tempLeftValue);
                } while ((int32)CMaths::Floor(HullPoints[nextLeft].y) == i);

                leftValue = HullPoints[left].x;
                leftDelta = CalcNewDeltaVal(&HullPoints[left], &HullPoints[nextLeft]);
                difference = CMaths::Ceil(HullPoints[left].y) - HullPoints[left].y;
                leftValue += difference * leftDelta;

                if (leftDelta < 0.0f)
                    tempLeftValue = MIN((int32)CMaths::Floor(leftValue), tempLeftValue);
            }
        }
        else
        {
            if (leftDelta < 0.0f)
                tempLeftValue = CMaths::Floor(leftValue);
            else
                tempLeftValue = CMaths::Floor(leftValue - leftDelta);
        }

        if (i == (int32)CMaths::Floor(HullPoints[nextRight].y))
        {
            if (i == iHighestY)
            {
                if (rightDelta >= 0.0f)
                {
                    do
                    {
                        tempRightValue = CMaths::Floor(HullPoints[nextRight].x);
                        right = nextRight;
                        nextRight = right + 1;
                        if (nextRight == NumHullPoints)
                            nextRight = 0;
                    } while (tempRightValue < (int32)CMaths::Floor(HullPoints[nextRight].x));
                }
                else
                {
                    tempRightValue = CMaths::Floor(rightValue - rightDelta);
                }
            }
            else
            {
                if (rightDelta >= 0.0f)
                    tempRightValue = CMaths::Floor(HullPoints[nextRight].x);
                else
                    tempRightValue = CMaths::Floor(rightValue - rightDelta);

                do
                {
                    right = nextRight;
                    nextRight = right + 1;
                    if (nextRight == NumHullPoints)
                        nextRight = 0;
                    tempRightValue = MAX((int32)CMaths::Floor(HullPoints[right].x), tempRightValue);
                } while ((int32)CMaths::Floor(HullPoints[nextRight].y) == i);

                rightValue = HullPoints[right].x;
                rightDelta = CalcNewDeltaVal(&HullPoints[right], &HullPoints[nextRight]);
                difference = CMaths::Ceil(HullPoints[right].y) - HullPoints[right].y;
                rightValue += difference * rightDelta;

                if (rightDelta >= 0.0f)
                    tempRightValue = MAX((int32)CMaths::Floor(rightValue), tempRightValue);
            }
        }
        else
        {
            if (rightDelta >= 0.0f)
                tempRightValue = CMaths::Floor(rightValue);
            else
                tempRightValue = CMaths::Floor(rightValue - rightDelta);
        }
    }

    for (Int32 E = 0; E < NumExtraBlocks; E++)
    {
        HitFunc(ExtraBlocksX[E], ExtraBlocksY[E]);
    }

    NumExtraBlocks = 0;
}
#endif

void CWorldScan::SetExtraRectangleToScan(float MinX, float MaxX, float MinY, float MaxY)
{
    Int32 X, Y;

    for (X = CMaths::Floor(MinX); X < (Int32)CMaths::Ceil(MaxX); X++)
    {
        for (Y = CMaths::Floor(MinY); Y < (Int32)CMaths::Ceil(MaxY); Y++)
        {
            // the other way round from Android
            ExtraBlocksX[NumExtraBlocks] = Y;
            ExtraBlocksY[NumExtraBlocks] = X;
            NumExtraBlocks++;
        }
    }
}
