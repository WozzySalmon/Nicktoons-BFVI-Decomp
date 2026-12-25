#ifndef GAME_AENTITYIOPACKET_H
#define GAME_AENTITYIOPACKET_H

#include "toshi/Defines.h"

struct AEntityIOPacket {
    AEntityIOPacket() {}
    AEntityIOPacket(TINT a_iMessage) { m_iMessage = a_iMessage; }
    // An initialiser list: with assignments the loops that send packets move
    // the kind out in the wrong order (ASavageCabbageTentacle).
    AEntityIOPacket(TINT a_iMessage, void *a_pData) : m_iMessage(a_iMessage), m_pData(a_pData) {}

    // The packets without data, by their kind (game/AEntityPackets.cpp).
    static AEntityIOPacket ms_oPacket1;
    static AEntityIOPacket ms_oPacket2;
    static AEntityIOPacket ms_oPacket3;
    static AEntityIOPacket ms_oPacket7;
    static AEntityIOPacket ms_oPacket11;
    static AEntityIOPacket ms_oPacket12;
    static AEntityIOPacket ms_oPacket13;
    static AEntityIOPacket ms_oPacket14;

    TINT m_iMessage;
    void *m_pData;
};

#endif
