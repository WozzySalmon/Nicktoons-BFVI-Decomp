#ifndef GAME_AENTITYIOPACKET_H
#define GAME_AENTITYIOPACKET_H

#include "toshi/Defines.h"

struct AEntityIOPacket {
    AEntityIOPacket() {}
    AEntityIOPacket(TINT a_iUnk0) { m_iMessage = a_iUnk0; }
    // An initialiser list: with assignments the loops that send packets move
    // the kind out in the wrong order (ASavageCabbageTentacle).
    AEntityIOPacket(TINT a_iUnk0, void *a_pUnk4) : m_iMessage(a_iUnk0), m_pData(a_pUnk4) {}

    // The packets without data, by their kind (game/AEntityPackets.cpp).
    static AEntityIOPacket ms_oPacket1 __asm__("lbl_80136260");
    static AEntityIOPacket ms_oPacket2 __asm__("lbl_80136268");
    static AEntityIOPacket ms_oPacket3 __asm__("lbl_80136270");
    static AEntityIOPacket ms_oPacket7 __asm__("lbl_80136278");
    static AEntityIOPacket ms_oPacket11 __asm__("lbl_80136280");
    static AEntityIOPacket ms_oPacket12 __asm__("lbl_80136288");
    static AEntityIOPacket ms_oPacket13 __asm__("lbl_80136290");
    static AEntityIOPacket ms_oPacket14 __asm__("lbl_80136298");

    TINT m_iMessage;
    void *m_pData;
};

#endif
