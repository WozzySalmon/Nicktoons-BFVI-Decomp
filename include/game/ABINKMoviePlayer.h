#ifndef GAME_ABINKMOVIEPLAYER_H
#define GAME_ABINKMOVIEPLAYER_H

#include "game/AMoviePlayer.h"

// The Bink movie player, as in OpenBarnyard/Unite's ABINKMoviePlayer. Only the
// fields and virtuals of this unit are declared so far.
class ABINKMoviePlayer : public AMoviePlayer {
public:
    virtual TBOOL IsMoviePlaying();
    virtual TBOOL IsMoviePaused();
    virtual TBOOL IsLooping();

    TBOOL m_bIsPlaying; // 0x24
    TBOOL m_bIsPaused;  // 0x28
    TBOOL m_bLoop;      // 0x2C
};

#endif
