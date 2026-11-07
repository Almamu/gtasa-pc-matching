// Partial: declarations are added as decompiled units need them.
#pragma once

#include "pathfind.h"

// 0x98 bytes: it's at 0x390 in CVehicle, and m_nVehicleFlags follows at 0x428
class CAutoPilot
{
public:
    CNodeAddress OldNode;
    CNodeAddress NewNode;
    CNodeAddress VeryOldNode;
    Int32 TimeToLeaveLink;
    Int32 TimeToGetToNextLink;
    CLinkAddress OldLink;
    CLinkAddress NewLink;
    CLinkAddress VeryOldLink;
    UInt32 LastTimeNotStuck;
    UInt32 LastTimeMoving;
    Int8 InvertDirVeryOldLink;
    Int8 InvertDirOldLink;
    Int8 InvertDirNewLink;
    uint8 _pad27[0x71];  // 0x27: not declared yet
};
