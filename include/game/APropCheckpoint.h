#ifndef GAME_APROPCHECKPOINT_H
#define GAME_APROPCHECKPOINT_H

#include "game/AInvisibleEntity.h"

class APropCheckpoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropCheckpoint();
    virtual ~APropCheckpoint();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT m_iReached; // 0xA0: whether it has been reached
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
