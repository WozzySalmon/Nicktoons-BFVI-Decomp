#ifndef GAME_APICKUPTYPEDATA_H
#define GAME_APICKUPTYPEDATA_H

#include "toshi/Defines.h"

// What a power-up's type sets (APickup::GetTypeData), from data/entities/Pickups.
struct APickupTypeData {
    TINT m_iUnused00;       // 0x0
    const TCHAR *m_szModel; // 0x4
    TINT m_iAmount;         // 0x8
    TFLOAT m_fDyingTime;    // 0xC
    TINT m_iNumFlashes;     // 0x10
    TINT m_iFadeTime;       // 0x14
};

#endif
