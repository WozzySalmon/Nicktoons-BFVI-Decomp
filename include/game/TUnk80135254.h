#ifndef GAME_TUNK80135254_H
#define GAME_TUNK80135254_H

#include "game/TUnkSingletonBase.h"

class ABaseEntity;
class TUnk7F07A9E0;

// The icons above the entities (0x44 bytes). Code in game/Unk7F07B17C.cpp.
class TUnk80135254 : public TUnkSingletonBase<TUnk80135254> {
public:
    enum {
        MAX_ICONS = 16
    };

    static TUnk80135254 *ms_pSingleton __asm__("lbl_80135254");

    TUnk80135254();
    ~TUnk80135254();

    void Update(TFLOAT a_fDeltaTime);
    // An icon above an entity, and takes it away.
    TUnk7F07A9E0 *Unk7F07B2E0(ABaseEntity *a_pEntity, TINT a_iIcon, TBOOL a_bTurns);
    void Unk7F07B38C(TUnk7F07A9E0 *a_pIcon);

    TUnk7F07A9E0 *m_apIcons[MAX_ICONS]; // 0x4
};

extern TUnk80135254 *lbl_80135254 __asm__("lbl_80135254");

#endif
