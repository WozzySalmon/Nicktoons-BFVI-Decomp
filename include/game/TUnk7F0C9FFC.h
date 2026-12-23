#ifndef GAME_TUNK7F0C9FFC_H
#define GAME_TUNK7F0C9FFC_H

#include "toshi/T2Vector.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class ACharEntity;
class TUnk7F082750;

// An object that an entity touched while it moved (0x60 bytes).
struct TUnk7F0C9FFCItem {
    TUnk7F0C9FFCItem() {}

    TUnk7F082750 *m_pObject;                         // 0x0
    TVector4 m_vNormal; // 0x10
    TCHAR m_szGroup[0x40];                           // 0x20: the collision group it hit
};

// The first five of them.
class TUnk7F0C9FFC : public T2Vector<TUnk7F0C9FFCItem, 5> {
public:
    // By the item's address (as TUnk7F0C4B38ResultAt).
    TUnk7F0C9FFCItem &GetItem(TINT a_iIndex)
    {
        TUnk7F0C9FFCItem *pItems = m_aItems;
        return *(TUnk7F0C9FFCItem *)(a_iIndex * sizeof(TUnk7F0C9FFCItem) + (TUINT)pItems);
    }
    // Adds an object, once.
    void Add(TUnk7F082750 *a_pObject, const TVector4 &a_rcNormal, const TCHAR *a_szGroup) __asm__("fn_7F0C9FFC");
};

// Moves the entity by a_rcMove, or as far as it can: the way it went, with
// where that is, and what it touched.
TVector4 fn_7F0C9AA0(ACharEntity *a_pEntity, const TVector4 &a_rcMove, TVector4 &a_rvPosition, TUnk7F0C9FFC *a_pTouched)
    __asm__("fn_7F0C9AA0");
// The same, sliding along what it hits. a_rvMove becomes the way it went.
TBOOL fn_7F0CA0B8(ACharEntity *a_pEntity, const TVector4 &a_rcStart, TVector4 &a_rvMove, TVector4 &a_rvPosition, TUnk7F0C9FFC *a_pTouched)
    __asm__("fn_7F0CA0B8");
#endif
