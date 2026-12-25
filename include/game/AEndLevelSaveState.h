#ifndef GAME_AENDLEVELSAVESTATE_H
#define GAME_AENDLEVELSAVESTATE_H

#include "game/SaveLoadSKU.h"

// Saves at the end of a level (0x2D8 bytes). Code in game/AEndLevelSaveState.cpp.
class AEndLevelSaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AEndLevelSaveState();
    virtual ~AEndLevelSaveState() {};
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual void OnRemoval();
    virtual void OnActivate();

    TINT m_iUnused2D4; // 0x2D4
};

#endif
