#ifndef GAME_TUNK7F110A9C_H
#define GAME_TUNK7F110A9C_H

#include "game/TUnk7F18BD34.h"

// An element on the screen of a running level (0x168 bytes); the layout isn't
// known. Code in game/Unk7F110A9C.cpp.
class TUnk7F110A9C : public TUnk7F18BD34 {
public:
    TUnk7F110A9C() __asm__("fn_7F110A9C");
    virtual ~TUnk7F110A9C();

    TUINT8 m_aUnk54[0x114];
};

#endif
