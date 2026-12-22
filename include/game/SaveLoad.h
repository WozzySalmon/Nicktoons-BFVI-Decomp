#ifndef GAME_SAVELOAD_H
#define GAME_SAVELOAD_H

#include "game/AGameState.h"
#include "toshi/TObject.h"

class SaveLoad : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~SaveLoad() {};
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUINT8 m_aUnk[0x28];
    TINT m_iUnk2C;
};

#endif
