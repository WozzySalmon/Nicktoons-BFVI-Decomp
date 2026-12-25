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
    virtual void StartLoad() = 0;
    virtual void StartSettingsSave() = 0;
    virtual void StartEndLevelSave() = 0;
    virtual void StartHeaderSave() = 0;
    virtual void StartAutosave() = 0;
    virtual void StartAutosaveCheck() = 0;
    virtual void StartLoadGameLoad() = 0;
    virtual void StartNewGameLoad() = 0;
    virtual void StartNewGameSave() = 0;
    virtual void StartChangedCardLoad() = 0;
    virtual TINT GetResult() = 0;

    TINT m_iOldRenderMask;
};

#endif
