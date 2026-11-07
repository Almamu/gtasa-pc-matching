// Partial: declarations are added as decompiled units need them.
#pragma once

class CEvent;

class CEventGroup
{
public:
    bool HasEvent(const CEvent *pEvent) const;
    CEvent *GetEventOfType(int Type) const;
};
