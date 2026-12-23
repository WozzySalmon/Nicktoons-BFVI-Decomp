#ifndef GAME_TUNK7F013A94_H
#define GAME_TUNK7F013A94_H

#include "game/AConsoleVar.h"
#include "game/TUnk7F01C094.h"

// Shows the list of sounds. The linker left its constructor out; only the
// console variable's name and two numbers are left of it. Code in
// game/ASoundDebugState.cpp.
class TUnk7F013A94 {
public:
    TUnk7F013A94() TSTRIPPED;
    virtual ~TUnk7F013A94();

    TUINT8 m_aUnk00[0x10];
    TUnk7F01C094 m_oList;       // 0x10
    AConsoleVar m_cvShowSounds; // 0x6DEC
};

#endif
