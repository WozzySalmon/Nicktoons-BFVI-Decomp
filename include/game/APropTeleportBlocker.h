#ifndef GAME_APROPTELEPORTBLOCKER_H
#define GAME_APROPTELEPORTBLOCKER_H

#include "game/AInvisibleEntity.h"

// A volume the companion can't teleport into or out of. Code in
// game/APropTeleportBlocker.cpp.
class APropTeleportBlocker : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropTeleportBlocker();

    APropTeleportBlocker();

    virtual void ProcessParams(AEntityParams *a_pProperties);

    TINT m_iPreventTeleportIn;  // 0xA0
    TINT m_iPreventTeleportOut; // 0xA4
};

#endif
