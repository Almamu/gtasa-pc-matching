#pragma once

#include "BugstarInterface.h"

class CBugstarNetwork;

class CBugstarPC : public CBugstarInterface
{
public:
    CBugstarPC(CBugstarNetwork *);
    virtual void Init();
    virtual void ReadConfigData();
};
