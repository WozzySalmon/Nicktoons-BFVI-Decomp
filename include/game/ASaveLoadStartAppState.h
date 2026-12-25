#ifndef GAME_ASAVELOADSTARTAPPSTATE_H
#define GAME_ASAVELOADSTARTAPPSTATE_H

#include "game/SaveLoadSKU.h"

class ASaveFile;

class ASaveLoadStartAppState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASaveLoadStartAppState(ASaveFile *a_pSaveData, TBOOL a_bBackground);
    virtual ~ASaveLoadStartAppState() {};
    virtual void OnRemoval();
};

#endif
