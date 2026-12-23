#ifndef GAME_AWORLDMATERIALHAL_H
#define GAME_AWORLDMATERIALHAL_H

#include "toshi/TObject.h"

// The material of the world's models (0x9C bytes); not a real layout yet.
// Code in game/Unk7F03A040.cpp.
class AWorldMaterialHAL {
    TDECLARE_CLASS();

public:
    AWorldMaterialHAL() __asm__("fn_7F03A5E0");

    TUINT8 m_aUnk00[0x7c];
    TINT m_iUnk7C; // 0x7C
    TUINT8 m_aUnk80[0x18];
};

#endif
