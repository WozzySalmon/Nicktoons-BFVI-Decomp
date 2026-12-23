#ifndef GAME_TUNK7F0C4B38_H
#define GAME_TUNK7F0C4B38_H

#include "toshi/Defines.h"

class ABaseEntity;
struct AEntityIOPacket;

class TUnk7F0C4B38 {
public:
    TUnk7F0C4B38(void *a_pOwner) __asm__("fn_7F0C4B38");
    virtual ~TUnk7F0C4B38();
    virtual void Unk7F0C4B8C(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4B8C__12TUnk7F0C4B38");
    virtual void Unk7F0C4B90() __asm__("Unk7F0C4B90__12TUnk7F0C4B38");
    virtual TUINT32 Unk7F0C4B94() const __asm__("fn_7F0C4B94");
    virtual void Unk7F0C4B9C(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");

    void *m_pOwner;    // 0x0
    TUINT32 m_uiUnk04; // 0x4
};

#endif
