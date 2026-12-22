#ifndef GAME_TUNK7F004000DATA_H
#define GAME_TUNK7F004000DATA_H

#include "game/TUnk7F004000Elem.h"

class TUnk7F004000Data {
public:
    TUINT8 m_aUnk00[0xc];
    TUnk7F004000Elem m_aElems[0x100];
    TUnk7F004000Elem &At(TINT a_iIndex) { return m_aElems[a_iIndex]; }
};

#endif
