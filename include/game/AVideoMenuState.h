#ifndef GAME_AVIDEOMENUSTATE_H
#define GAME_AVIDEOMENUSTATE_H

#include "game/ABaseMenuState.h"

class AVideoMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AVideoMenuState();
    virtual ~AVideoMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    TCHAR m_szUnk15CC[0x40]; // 0x15CC: the name of the movie to play
};

#endif
