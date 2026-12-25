#ifndef GAME_ASYNCAUTOSAVESTATE_H
#define GAME_ASYNCAUTOSAVESTATE_H

#include "game/SaveLoadSKU.h"

class ASyncAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASyncAutosaveState();
    virtual ~ASyncAutosaveState() {};
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual void OnRemoval();
};

#endif
