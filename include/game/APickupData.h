#ifndef GAME_APICKUPDATA_H
#define GAME_APICKUPDATA_H

#include "toshi/Defines.h"

// What all pickups share (OpenToshi's), 0x18 bytes: the object at lbl_801355B4.
class APickupData {
public:
    struct Data {
        TFLOAT m_fUnk00;
        TFLOAT m_fRange;        // 0x4: how near a player has to come
        TFLOAT m_fAcceleration; // 0x8
        TUINT8 m_aUnk0C[0x94 - 0xC];
        TFLOAT m_fUnk94;
        TFLOAT m_fUnk98;
        TFLOAT m_fDropDelay;    // 0x9C: until a dropped one looks for a player
    };

    APickupData() __asm__("fn_7F13BD70");
    ~APickupData();

    // The model of a pickup type.
    const TCHAR *Unk7F13C330(TUINT8 a_uiType) __asm__("fn_7F13C330");

    TUINT8 m_aUnk00[0x10];
    Data *m_pData;
    TINT m_iUnk14; // the particle a picked-up thing gives off
};

extern APickupData *lbl_801355B4 __asm__("lbl_801355B4");

#endif
