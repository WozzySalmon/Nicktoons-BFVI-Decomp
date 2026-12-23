#ifndef GAME_TUNK80135254_H
#define GAME_TUNK80135254_H

#include "toshi/Defines.h"

class ABaseEntity;

// Something of the player HUD (0x44 bytes). Code in game/Unk7F07B17C.cpp.
class TUnk80135254 {
public:
    TUnk80135254() __asm__("fn_7F07B17C");
    ~TUnk80135254();

    // An icon above an entity.
    void *Unk7F07B2E0(ABaseEntity *a_pEntity, TINT a_iIcon, TINT a_iUnk) __asm__("fn_7F07B2E0");
    void Unk7F07B38C(void *a_pIcon) __asm__("fn_7F07B38C");

    TUINT8 m_aUnk00[0x44];
};

extern TUnk80135254 *lbl_80135254 __asm__("lbl_80135254");

#endif
