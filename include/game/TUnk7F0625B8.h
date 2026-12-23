#ifndef GAME_TUNK7F0625B8_H
#define GAME_TUNK7F0625B8_H

#include "game/TUnk7F06147C.h"
#include "game/TUnk7F062698.h"

// A box with the pickups of a level (only its destructor is left in the
// game). Code in game/Unk7F0625B8.cpp.
class TUnk7F0625B8 : public TUnk7F07347C {
public:
    TUnk7F0625B8();
    virtual ~TUnk7F0625B8();

    TUnk7F06F588 m_oTable;   // 0xD8
    TUnk7F071B74 m_oText1;   // 0x14C
    TUnk7F062BD0 m_oCounts;  // 0x2C0
    TUnk7F071B74 m_oText2;   // 0x350
    TString16 m_strUnk4C4;   // 0x4C4
    TUnk7F06147C m_oUnk4D0;  // 0x4D0
};

#endif
