#ifndef GAME_AUSEPROMPTMANAGER_H
#define GAME_AUSEPROMPTMANAGER_H

#include "game/ACollisionFunctor.h"
#include "game/AUsePrompt.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2DList.h"

// The pictures of the button that uses an entity (0x18 bytes): 50 of them, for
// those that ask. Code in game/AUsePromptManager.cpp.
class AUsePromptManager : public TStaticSingleton<AUsePromptManager> {
public:
    // Ignores what isn't an entity, and the entities that are hidden.
    class Functor : public ACollisionFunctor {
    public:
        virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
        virtual ~Functor() {}
    };

    static const TINT MAX_PICTURES;

    static AUsePromptManager *ms_pSingleton __asm__("lbl_80135250");

    AUsePromptManager();
    ~AUsePromptManager();

    void Update(TFLOAT a_fDeltaTime);
    // One that isn't in use, or TNULL; and gives it back.
    AUsePrompt *AddPicture(TINT a_iKind);
    void RemovePicture(AUsePrompt *a_pPicture);

    T2DList<AUsePrompt> m_oFree;  // 0x4
    T2DList<AUsePrompt> m_oInUse; // 0xC
    Functor m_oFunctor;             // 0x14
};

extern AUsePromptManager *lbl_80135250 __asm__("lbl_80135250");

#endif
