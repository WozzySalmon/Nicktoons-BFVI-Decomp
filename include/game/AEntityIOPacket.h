#ifndef GAME_AENTITYIOPACKET_H
#define GAME_AENTITYIOPACKET_H

#include "toshi/Defines.h"

struct AEntityIOPacket {
    AEntityIOPacket() {}
    AEntityIOPacket(TINT a_iUnk0, void *a_pUnk4)
    {
        m_iUnk0 = a_iUnk0;
        m_pUnk4 = a_pUnk4;
    }

    TINT m_iUnk0;
    void *m_pUnk4;
};

#endif
