#ifndef GAME_ALOADLEVELSTATE_H
#define GAME_ALOADLEVELSTATE_H

#include "toshi/Defines.h"

class ALoadLevelState {
public:
    ALoadLevelState(const TCHAR *a_szName) __asm__("fn_7F040300");

    TUINT8 m_aUnk[0x4f0];
};

#endif
