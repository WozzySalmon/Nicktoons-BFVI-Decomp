#ifndef GAME_APROPCHECKPOINT_H
#define GAME_APROPCHECKPOINT_H

#include "game/AInvisibleEntity.h"

class APropCheckpoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropCheckpoint();
    virtual ~APropCheckpoint();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT m_iUnkA0; // 0xA0: whether it has been reached
    TUINT8 m_aUnkA4[0xc];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
