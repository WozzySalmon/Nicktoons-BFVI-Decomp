#ifndef GAME_TUNK7F03FFA4_H
#define GAME_TUNK7F03FFA4_H

#include "game/TUnk7F008A70.h"

// The buttons that work in a level (0x24 bytes): pause and the trophy viewer.
// Code in game/Unk7F03FFA4.cpp.
class TUnk7F03FFA4 {
public:
    TUnk7F03FFA4();

    TBOOL Update(TFLOAT a_fDeltaTime);
    void Start();
    void Stop();
    void Reset();

    TUnk7F008A70 m_oInput; // 0x0
    virtual ~TUnk7F03FFA4();
};

#endif
