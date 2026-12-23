#ifndef GAME_TUNK7F043D8C_H
#define GAME_TUNK7F043D8C_H

#include "game/AMovieState.h"

// Plays a movie with a text (0x7F0 bytes; code in game/Unk7F043D8C.cpp).
class TUnk7F043D8C : public AMovieState {
public:
    TUnk7F043D8C(TINT a_iText, const TCHAR *a_szName, TINT a_iArg1, TINT a_iArg2, AGameState *a_pNext) __asm__("fn_7F043D8C");

    TUINT8 m_aUnk48C[0x364];
};

#endif
