#ifndef GAME_TUNK7F086C6C_H
#define GAME_TUNK7F086C6C_H

// A collision filter that skips entities that aren't visible. Its vtable and
// functions are in game/Unk7F086C6C.cpp; no code left in the game uses it.
#pragma interface

#include "game/ABaseEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionObject.h"

class TUnk7F086C6C : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject);
    virtual ~TUnk7F086C6C();
};

inline TBOOL TUnk7F086C6C::HitIgnorableObject(ACollisionObject *a_pObject)
{
    ABaseEntity *pEntity = (ABaseEntity *)a_pObject->m_pOwner;
    if ((a_pObject->m_iType == 1 || a_pObject->m_iType == 2) && !pEntity->IsFlagged(4))
        return TTRUE;
    return TFALSE;
}

inline TBOOL TUnk7F086C6C::HitNonSolidObject(ACollisionObject *a_pObject)
{
    if (a_pObject)
        return TFALSE;
    return TFALSE;
}

inline TUnk7F086C6C::~TUnk7F086C6C() {}

#endif
