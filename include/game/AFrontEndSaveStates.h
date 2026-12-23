#ifndef GAME_AFRONTENDSAVESTATES_H
#define GAME_AFRONTENDSAVESTATES_H

#include "game/SaveLoadSKU.h"

class APreLoadGameMenuState;
class APreNewGameMenuState;
class TUnk7F240314;

// The states that load or save while a front end menu waits. Each one's code
// is in its own file (game/Unk7F056D40.cpp, Unk7F056F40.cpp, Unk7F058590.cpp).

// Loads for APreNewGameMenuState and gives it the result.
class AFrontEndNewGameLoad : public SaveLoadSKU {
public:
    AFrontEndNewGameLoad(APreNewGameMenuState *a_pOwner, void *a_pData);

    TUINT8 m_aUnk[0x2D0];
    APreNewGameMenuState *m_pOwner; // 0x2D4
};

// Saves for a new game menu and writes the result to *a_piResult.
class AFrontEndNewGameSave : public SaveLoadSKU {
public:
    AFrontEndNewGameSave(TINT *a_piResult, TUnk7F240314 *a_pData);

    TUINT8 m_aUnk[0x2D8];
};

// Loads for APreLoadGameMenuState and tells it whether that worked.
class AFrontEndLoadGameLoad : public SaveLoadSKU {
public:
    AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, void *a_pSaveData);

    TUINT8 m_aUnk[0x2D0];
    APreLoadGameMenuState *m_pMenuState; // 0x2D4
};

#endif
