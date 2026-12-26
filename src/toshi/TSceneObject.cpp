// Unit 0x7F17FE5C-END: TSceneObject.
#include <new>
#include "toshi/TNullSceneResource.h"

TDEFINE_CLASS(TSceneObject, TResource, 0x10000, 4);

TDEFINE_CLASS(TNullSceneResource, TSceneObject, 0x10000, 4);

TSceneObject::TSceneObject()
{
    m_uiFlags = 2;
    m_eState |= STATE_SCENEOBJECT;
}

TSceneObject::~TSceneObject()
{
}

TBOOL TSceneObject::Update(TScene &a_rScene)
{
    TResource *pFirst = Child();
    TResource *pNext = TNULL;
    for (TResource *p = pFirst; p != TNULL; p = pNext) {
        pNext = p->Next();
        if (pNext == pFirst)
            pNext = TNULL;
        if (p->m_eState & STATE_SCENEOBJECT)
            ((TSceneObject *)p)->Update(a_rScene);
    }
    return TTRUE;
}

TBOOL TSceneObject::Render(TScene &a_rScene)
{
    if (m_uiFlags & 2) {
        TResource *pFirst = Child();
        TResource *pNext = TNULL;
        for (TResource *p = pFirst; p != TNULL; p = pNext) {
            pNext = p->Next();
            if (pNext == pFirst)
                pNext = TNULL;
            if ((p->m_eState & STATE_SCENEOBJECT) && ((TSceneObject *)p)->m_uiFlags & 2)
                ((TSceneObject *)p)->Render(a_rScene);
        }
    }
    return TTRUE;
}

TBOOL TSceneObject::CountResources(TResourceCount *a_pCount)
{
    TResource *pFirst = Child();
    TResource *pNext = TNULL;
    for (TResource *p = pFirst; p != TNULL; p = pNext) {
        pNext = p->Next();
        if (pNext == pFirst)
            pNext = TNULL;
        if (p->m_eState & STATE_SCENEOBJECT)
            ((TSceneObject *)p)->CountResources(a_pCount);
        else
            a_pCount->m_uiCount += 1;
    }
    return TTRUE;
}

void TSceneObject::GetIdentity(TMatrix44 *a_pMatrix)
{
    a_pMatrix->Identity();
}

TNullSceneResource::TNullSceneResource()
{
}

TNullSceneResource::~TNullSceneResource()
{
}
