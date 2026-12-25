#ifndef GAME_ATEXTMOVIESTATE_H
#define GAME_ATEXTMOVIESTATE_H

#include "game/AMovieState.h"
#include "game/AGUIButton.h"

// Plays a movie with a text over it (0x7F0 bytes).
class ATextMovieState : public AMovieState {
public:
    ATextMovieState(TINT a_iText, const TCHAR *a_szName, TINT a_iSound, TINT a_iOfLanguage, AGameState *a_pNext);
    virtual ~ATextMovieState();
    virtual void PlayMovie(TINT a_iFlags);

    void SetText(TINT a_iText);

    AGUIButton m_oText; // 0x48C
};

#endif
