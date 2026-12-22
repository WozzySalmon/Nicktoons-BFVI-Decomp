#ifndef GAME_APICKUP_H
#define GAME_APICKUP_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"

class APickup {
    void Unk7F140010() __asm__("fn_7F139FBC");
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x12c];
};

#endif
