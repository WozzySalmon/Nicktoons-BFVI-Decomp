#ifndef GAME_APROPPLATFORM_H
#define GAME_APROPPLATFORM_H

#include "game/AProp.h"

// A moving platform (0x23C bytes; its fields aren't known yet). Code in
// game/Unk7F123C34.cpp.
class APropPlatform : public AProp {
    TDECLARE_CLASS();

public:
    APropPlatform() __asm__("fn_7F123FA4");
    virtual ~APropPlatform();
};

#endif
