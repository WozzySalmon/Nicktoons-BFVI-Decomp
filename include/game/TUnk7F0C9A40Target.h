#ifndef GAME_TUNK7F0C9A40TARGET_H
#define GAME_TUNK7F0C9A40TARGET_H

#include "toshi/TVector4.h"

// What AInvisibleEntity::Unk7F0C9A40 returns: the entity's collision box.
struct TUnk7F0C9A40Target {
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;  // 0x10
    TVector4 m_vUnk20;  // 0x20
    TUINT8 m_aUnk30[0x50];
    TUINT32 m_uiUnk80;  // 0x80: flags
    TUINT8 m_aUnk84[0x8];
    TINT m_iUnk8C;      // 0x8C
};

#endif
