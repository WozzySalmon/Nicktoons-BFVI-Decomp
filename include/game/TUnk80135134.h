#ifndef GAME_TUNK80135134_H
#define GAME_TUNK80135134_H

#include "game/ACamera.h"

// The camera manager.
class TUnk80135134 {
public:
    // The camera in use.
    ACamera *Unk7F029DBC() __asm__("fn_7F029DBC");

    // Changes to camera a_iIndex.
    void Unk7F029DD0(TINT a_iIndex) __asm__("fn_7F029DD0");

    TINT m_iUnk00; // 0x0
    TINT m_iUnk04; // 0x4: 1 while a scripted camera is in use
};

extern TUnk80135134 *lbl_80135134;

#endif
