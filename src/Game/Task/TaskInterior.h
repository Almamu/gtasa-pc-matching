// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "../Core/dma.h"

class CPed;
class InteriorGroup_c;
struct InteriorInfo_t;
class Interior_c;

class CTaskInteriorBeInHouse : public CTaskComplex
{
    InteriorGroup_c *m_pInteriorGroup;
    Interior_c *m_pCurrInterior;
    InteriorInfo_t *m_pCurrInteriorInfo;
public:
    CTaskInteriorBeInHouse(InteriorGroup_c *pInteriorGroup);
    virtual ~CTaskInteriorBeInHouse();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskInteriorBeInOffice : public CTaskComplex
{
    InteriorGroup_c *m_pInteriorGroup;
    Interior_c *m_pCurrInterior;
    InteriorInfo_t *m_pCurrInteriorInfo;
public:
    CTaskInteriorBeInOffice(InteriorGroup_c *pInteriorGroup);
    virtual ~CTaskInteriorBeInOffice();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// Android's derives from CTaskComplexWander, and TaskGoTo.h isn't in src yet: only its size matters here
class CTaskInteriorBeInShop : public CTaskComplex
{
    uint8 _pad0C[0x34 - 0x0C];
public:
    CTaskInteriorBeInShop(InteriorGroup_c *pInteriorGroup);
    virtual ~CTaskInteriorBeInShop();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskInteriorShopKeeper : public CTaskComplex
{
public:
    bool8 m_startServeAnim;
private:
    InteriorGroup_c *m_pInteriorGroup;
    bool8 m_isSetup;
    InteriorInfo_t *m_pInteriorInfo;
    Interior_c *m_pInterior;
public:
    CTaskInteriorShopKeeper(InteriorGroup_c *pInteriorGroup, bool8 isSetup);
    virtual ~CTaskInteriorShopKeeper();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
