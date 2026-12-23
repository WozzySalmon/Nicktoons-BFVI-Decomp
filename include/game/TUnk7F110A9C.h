#ifndef GAME_TUNK7F110A9C_H
#define GAME_TUNK7F110A9C_H

#include "game/TUnk7F18BD34.h"
#include "game/TUnk7F18DF4C.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/TString16.h"

// Shows the players' health and energy as text, to test the game (0x168
// bytes). Code in game/Unk7F110A9C.cpp.
class TUnk7F110A9C : public TUnk7F18BD34, public TUnkSingletonBase<TUnk7F110A9C> {
public:
    enum {
        NUM_LINES = 2 // one for each player
    };

    TUnk7F110A9C();
    virtual ~TUnk7F110A9C();
    virtual void Tick(TFLOAT a_fDeltaTime);

    static TUnk7F110A9C *ms_pSingleton __asm__("lbl_80135594");

    // 0x54 is the empty base.
    TUnk7F18DF4C m_aTexts[NUM_LINES]; // 0x58
    TString16 m_aStrings[NUM_LINES];  // 0x150
};

#endif
