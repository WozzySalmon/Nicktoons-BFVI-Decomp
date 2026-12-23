#ifndef GAME_APROPPLATFORM_H
#define GAME_APROPPLATFORM_H

#include "game/AProp.h"

// A moving platform (0x23C bytes; most of its fields aren't known yet). Code
// in game/Unk7F123C34.cpp.
class APropPlatform : public AProp {
    TDECLARE_CLASS();

public:
    APropPlatform() __asm__("fn_7F123FA4");
    virtual ~APropPlatform();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F124E24");
    virtual void Unk7F0C27F4() __asm__("fn_7F124654");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F124190");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F124800");
    virtual TVector4 Unk7F0C293C(void *a_pUnk, ABaseEntity *a_pEntity) __asm__("fn_7F1255BC");

    TUINT m_uiFlags140;       // 0x140
    TINT m_iAnimIdle;         // 0x144
    TUINT8 m_aUnk148[0xF4];
};

#endif
