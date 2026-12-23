#ifndef GAME_TUNK7F06147C_H
#define GAME_TUNK7F06147C_H

#include "game/TUnk7F0637FC.h"
#include "game/TUnk7F06F588.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"
#include "toshi/TString16.h"

// Classes of which only the destructor is left in the game.

// Two elements that it deletes and a string (0x68 bytes). Code in
// game/Unk7F06147C.cpp.
class TUnk7F06147C : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F06147C();

    TUnk7F18BD34 *m_pUnk54; // 0x54
    TUnk7F18BD34 *m_pUnk58; // 0x58
    TString16 m_strUnk5C;   // 0x5C
};

// A box with what a level has. Code in game/Unk7F060120.cpp.
class TUnk7F060120 : public TUnk7F07347C {
public:
    TUnk7F060120();
    virtual ~TUnk7F060120();

    TUnk7F06F588 m_oTable;    // 0xD8
    TUnk7F071B74 m_oText;     // 0x14C
    TUnk7F064078 m_oPlaces;   // 0x2C0
    TUnk7F06147C m_oUnk364;   // 0x364
};

#endif
