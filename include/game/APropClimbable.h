#ifndef GAME_APROPCLIMBABLE_H
#define GAME_APROPCLIMBABLE_H

#include "game/AInvisibleEntity.h"

// A volume a character can climb. Code in game/Unk7F11F0D0.cpp.
class APropClimbable : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropClimbable();
    virtual ~APropClimbable();

    virtual void Unk7F0C210C(TFLOAT a_fValue);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pReader);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT m_iType;
    TUINT8 m_aUnkA4[0xc];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
