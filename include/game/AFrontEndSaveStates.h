#ifndef GAME_AFRONTENDSAVESTATES_H
#define GAME_AFRONTENDSAVESTATES_H

#include "game/SaveLoadSKU.h"

class APreLoadGameMenuState;
class APreNewGameMenuState;

// The states that load or save while a front end menu waits. Each one's code
// is in its own file (game/Unk7F056D40.cpp, Unk7F056F40.cpp, Unk7F058590.cpp).

// Loads for APreNewGameMenuState and gives it the result.
class AFrontEndNewGameLoad : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AFrontEndNewGameLoad(APreNewGameMenuState *a_pOwner, TUnk7F0A7C60 *a_pSaveData);
    virtual ~AFrontEndNewGameLoad() {};
    virtual TBOOL WasControllerRemoved();
    virtual void OnRemoval();

    APreNewGameMenuState *m_pOwner; // 0x2D4
};

// Saves for a new game menu and writes the result to *a_piResult.
class AFrontEndNewGameSave : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AFrontEndNewGameSave(TINT *a_piResult, TUnk7F0A7C60 *a_pSaveData);
    virtual ~AFrontEndNewGameSave() {};
    virtual TBOOL WasControllerRemoved();
    virtual void OnRemoval();

    TINT *m_piResult;               // 0x2D4
    TUnk7F0A7C60 *m_pGivenSaveData; // 0x2D8
};

// Loads for APreLoadGameMenuState and tells it whether that worked.
class AFrontEndLoadGameLoad : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~AFrontEndLoadGameLoad() {};
    AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, TUnk7F0A7C60 *a_pSaveData);
    virtual void OnRemoval();

    APreLoadGameMenuState *m_pMenuState; // 0x2D4
};

#endif
