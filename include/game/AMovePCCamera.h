#ifndef GAME_AMOVEPCCAMERA_H
#define GAME_AMOVEPCCAMERA_H

#include "game/AFreeCamera.h"

// A free camera that moves the players (0x320 bytes). Code in
// game/Unk7F02E010.cpp.
class AMovePCCamera : public AFreeCamera {
    TDECLARE_CLASS();

public:
    AMovePCCamera() __asm__("fn_7F02E080");
    virtual ~AMovePCCamera();

    void Unk7F02E1C8() __asm__("fn_7F02E1C8");

    TUINT8 m_aUnk310[0x10];
};

#endif
