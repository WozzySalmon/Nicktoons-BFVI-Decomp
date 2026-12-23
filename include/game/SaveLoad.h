#ifndef GAME_SAVELOAD_H
#define GAME_SAVELOAD_H

#include "game/AGameState.h"

// The base of SaveLoadSKU, which has the code behind the pure virtuals.
class SaveLoad : public AGameState {
    TDECLARE_CLASS();

public:
    SaveLoad();
    virtual ~SaveLoad() {};
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual TINT Unk26() = 0;

    TINT m_iUnk2C;
};

#endif
