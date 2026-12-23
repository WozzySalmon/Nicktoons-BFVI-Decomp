#ifndef GAME_TUNK7F043D8C_H
#define GAME_TUNK7F043D8C_H

#include "game/AMovieState.h"
#include "game/TUnk7F0683D0.h"

// Plays a movie with a text over it (0x7F0 bytes).
class TUnk7F043D8C : public AMovieState {
public:
    TUnk7F043D8C(TINT a_iText, const TCHAR *a_szName, TINT a_iArg1, TINT a_iArg2, AGameState *a_pNext);
    virtual ~TUnk7F043D8C();
    virtual void Unk7F042DC0(TINT a_iFlags);

    void SetText(TINT a_iText);

    TUnk7F0683D0 m_oText; // 0x48C
};

#endif
