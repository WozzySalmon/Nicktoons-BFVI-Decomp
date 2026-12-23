#ifndef GAME_TUNK80135084_H
#define GAME_TUNK80135084_H

#include "toshi/Defines.h"

// The models and animations that are loaded (0x1574 bytes; the object at
// lbl_80135084). Code in game/Unk7F005200.cpp.
class TUnk80135084 {
public:
    // Lets go of all of them.
    void Unk7F006C50() __asm__("fn_7F006C50");

    TUINT8 m_aUnk00[0x1570];

    virtual ~TUnk80135084();
};

extern TUnk80135084 *lbl_80135084 __asm__("lbl_80135084");

#endif
