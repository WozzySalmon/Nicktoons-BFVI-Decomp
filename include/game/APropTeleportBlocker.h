#ifndef GAME_APROPTELEPORTBLOCKER_H
#define GAME_APROPTELEPORTBLOCKER_H

#include "game/AInvisibleEntity.h"

// A volume the companion can't teleport into or out of. Code in
// game/Unk7F1318C8.cpp.
class APropTeleportBlocker : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropTeleportBlocker();

    APropTeleportBlocker() __asm__("fn_7F131938");

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);

    TINT m_iPreventTeleportIn;  // 0xA0
    TINT m_iPreventTeleportOut; // 0xA4
    TUINT8 m_aUnkA8[8];
};

#endif
