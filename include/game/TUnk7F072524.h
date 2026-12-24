#ifndef GAME_TUNK7F072524_H
#define GAME_TUNK7F072524_H

#include "game/T2GUIPolygon.h"

// An element with a picture in it (0xBC bytes). Only its destructor is left
// in the game. Code in game/Unk7F072524.cpp.
class TUnk7F072524 : public T2GUIElement {
public:
    virtual ~TUnk7F072524();

    T2GUIPolygon m_oPicture; // 0x54
};

#endif
