#ifndef GAME_AMOVEHELPER_H
#define GAME_AMOVEHELPER_H

#include "toshi/T2Vector.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class ACharEntity;
class ACollisionObject;

// An object that an entity touched while it moved (0x60 bytes).
struct AMoveHelperObjectTouched {
    AMoveHelperObjectTouched() {}

    ACollisionObject *m_pObject;                         // 0x0
    TVector4 m_vNormal; // 0x10
    TCHAR m_szGroup[0x40];                           // 0x20: the collision group it hit
};

// The first five of them.
class AMoveHelperTouchList : public T2Vector<AMoveHelperObjectTouched, 5> {
public:
    // By the item's address (as TUnk7F0C4B38ResultAt).
    AMoveHelperObjectTouched &GetItem(TINT a_iIndex)
    {
        AMoveHelperObjectTouched *pItems = m_aItems;
        return *(AMoveHelperObjectTouched *)(a_iIndex * sizeof(AMoveHelperObjectTouched) + (TUINT)pItems);
    }
    // Adds an object, once.
    void Add(ACollisionObject *a_pObject, const TVector4 &a_rcNormal, const TCHAR *a_szGroup);
};

// Moves an entity's box through the world (OpenToshi's class of this name; the
// classes above are inside it there). Code in game/AMoveHelper.cpp.
class AMoveHelper {
public:
    // Moves the entity by a_rcMove, or as far as it can: the way it went, with
    // where that is, and what it touched.
    static TVector4 PerformClampedMove(ACharEntity *a_pEntity, const TVector4 &a_rcMove, TVector4 &a_rvPosition,
                                       AMoveHelperTouchList *a_pTouched);
    // The same, sliding along what it hits. a_rvMove becomes the way it went.
    static TBOOL SlideMove(ACharEntity *a_pEntity, const TVector4 &a_rcStart, TVector4 &a_rvMove, TVector4 &a_rvPosition,
                           AMoveHelperTouchList *a_pTouched);
};

#endif
