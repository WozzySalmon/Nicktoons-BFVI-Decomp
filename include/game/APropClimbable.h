#ifndef GAME_APROPCLIMBABLE_H
#define GAME_APROPCLIMBABLE_H

#include "game/AInvisibleEntity.h"

// A volume a character can climb. Code in game/APropClimbable.cpp.
class APropClimbable : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropClimbable();
    virtual ~APropClimbable();

    virtual void Tick(TFLOAT a_fValue);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pReader);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT m_iType;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
