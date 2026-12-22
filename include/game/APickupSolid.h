#ifndef GAME_APICKUPSOLID_H
#define GAME_APICKUPSOLID_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"

class APickupSolid {
    TDECLARE_CLASS();

public:
    void Unk7F13AD08() __asm__("fn_7F13AD08");
    void Unk7F13AA98() __asm__("fn_7F13AA98");
    void Unk7F13C7E8() __asm__("fn_7F13C7E8");
    void Unk7F13C81C() __asm__("fn_7F13C81C");
    void Unk7F13C850() __asm__("fn_7F13C850");
    void Unk7F13CA20();
    void Unk7F13CA24();
    TINT Unk7F13CAF8();
    TFLOAT Unk7F13CB00();
    TINT Unk7F13CB0C();
    void Unk7F13CB14(TFLOAT a_fValue);

    TUINT8 m_aUnk[0xc8];
    TFLOAT m_fUnkC8;
    TUINT8 m_aUnkCC[0x70];
};

#endif
