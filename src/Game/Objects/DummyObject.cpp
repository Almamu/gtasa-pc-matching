#include "DummyObject.h"
#include "Object.h"
#include "../Buildings/IplStore.h"
#include "../Control/script.h"

CDummyObject::CDummyObject()
{
}

// matches with its funclet in try-func.py, but isn't accepted: the link can't name its funclets' table in an object with
// rwplcore.h's #pragma comment records (docs/symptoms/2026-11-06-1803-funclets-of-a-file-with-rw-headers-break-the-link.md)
CDummyObject::CDummyObject(CObject *pObject)
{
    SetModelIndexNoCreate(pObject->GetModelIndex());

    if (pObject->GetRwObject())
        AttachToRwObject(pObject->GetRwObject(), true);
    pObject->DetachFromRwObject();

    SetIplIndex(pObject->GetIplIndex());
    SetAreaCode(pObject->GetAreaCode());

    CIplStore::IncludeEntity(GetIplIndex(), this);
}

CDummyObject::~CDummyObject()
{
}

CObject *CDummyObject::CreateObject()
{
    m_nFlags.bImBeingRendered = true;
    CObject *pObject = CObject::Create(this);
    m_nFlags.bImBeingRendered = false;

    if (pObject == NULL)
        return NULL;

    // brain type 1: an object's script brain
    CTheScripts::ScriptsForBrains.CheckIfNewEntityNeedsScript(pObject, 1, NULL);

    m_nFlags.bIsVisible = false;
    m_nFlags.bUsesCollision = false;

    pObject->SetLod(GetLod());
    SetLod(NULL);

    return pObject;
}

void CDummyObject::UpdateFromObject(CObject *pObject)
{
    m_nFlags.bIsVisible = true;
    m_nFlags.bUsesCollision = true;

    pObject->m_nFlags.bImBeingRendered = true;
    AttachToRwObject(pObject->GetRwObject(), false);
    pObject->m_nFlags.bImBeingRendered = false;

    UpdateRwMatrix();

    pObject->DetachFromRwObject();

    if (pObject->GetIplIndex() > 0 && CIplStore::IsIgnored(pObject->GetIplIndex()))
    {
        m_nFlags.bRenderDamaged = pObject->m_nFlags.bRenderDamaged;
        m_nFlags.bIsVisible = pObject->m_nFlags.bIsVisible;
        m_nFlags.bUsesCollision = pObject->m_nFlags.bUsesCollision;
    }

    SetLod(pObject->GetLod());
    pObject->SetLod(NULL);
}
