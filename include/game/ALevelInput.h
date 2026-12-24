#ifndef GAME_ALEVELINPUT_H
#define GAME_ALEVELINPUT_H

#include "game/AInputHelper.h"

// The buttons that work in a level (0x24 bytes): pause and the trophy viewer.
// Code in game/Unk7F03FFA4.cpp.
class ALevelInput {
public:
    ALevelInput();

    TBOOL Update(TFLOAT a_fDeltaTime);
    void Start();
    void Stop();
    void Reset();

    AInputHelper m_oInput; // 0x0
    virtual ~ALevelInput();
};

#endif
