#ifndef GAME_TUNK80135250_H
#define GAME_TUNK80135250_H

#include "game/ACollisionFunctor.h"
#include "game/TUnk7F07A048.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"

// The pictures of the button that uses an entity (0x18 bytes): 50 of them, for
// those that ask. Code in game/Unk7F07A4C8.cpp.
class TUnk80135250 : public TUnkSingletonBase<TUnk80135250> {
public:
    // Ignores what isn't an entity, and the entities that are hidden.
    class Functor : public ACollisionFunctor {
    public:
        virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
        virtual ~Functor() {}
    };

    static const TINT MAX_PICTURES;

    static TUnk80135250 *ms_pSingleton __asm__("lbl_80135250");

    TUnk80135250();
    ~TUnk80135250();

    void Update(TFLOAT a_fDeltaTime);
    // One that isn't in use, or TNULL; and gives it back.
    TUnk7F07A048 *AddPicture(TINT a_iKind);
    void RemovePicture(TUnk7F07A048 *a_pPicture);

    T2DList<TUnk7F07A048> m_oFree;  // 0x4
    T2DList<TUnk7F07A048> m_oInUse; // 0xC
    Functor m_oFunctor;             // 0x14
};

extern TUnk80135250 *lbl_80135250 __asm__("lbl_80135250");

#endif
