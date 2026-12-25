#ifndef GAME_AVISIBLEONLYFUNCTOR_H
#define GAME_AVISIBLEONLYFUNCTOR_H

// A collision filter that skips entities that aren't visible. Its vtable and
// functions are in game/AVisibleOnlyFunctor.cpp; no code left in the game uses it.
#pragma interface

#include "game/ABaseEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionObject.h"

class AVisibleOnlyFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject);
    virtual ~AVisibleOnlyFunctor();
};

inline TBOOL AVisibleOnlyFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    ABaseEntity *pEntity = (ABaseEntity *)a_pObject->m_pOwner;
    if ((a_pObject->m_iType == 1 || a_pObject->m_iType == 2) && !pEntity->IsFlagged(AEntityFlags::FLAG_Visible))
        return TTRUE;
    return TFALSE;
}

inline TBOOL AVisibleOnlyFunctor::HitNonSolidObject(ACollisionObject *a_pObject)
{
    if (a_pObject)
        return TFALSE;
    return TFALSE;
}

inline AVisibleOnlyFunctor::~AVisibleOnlyFunctor() {}

#endif
