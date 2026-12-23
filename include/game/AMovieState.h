#ifndef GAME_AMOVIESTATE_H
#define GAME_AMOVIESTATE_H

#include "toshi/Defines.h"

class AGameState;

// Plays a movie, then enters the state a_pNext (0x48C bytes).
class AMovieState {
public:
    AMovieState(const TCHAR *a_szName, TINT a_iArg1, TINT a_iArg2, AGameState *a_pNext) __asm__("fn_7F0427A4");

    TUINT8 m_aUnk[0x478];
    TINT m_iUnk478; // 0x478
    TUINT8 m_aUnk47C[0x10];
};

#endif
