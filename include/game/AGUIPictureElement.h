#ifndef GAME_AGUIPICTUREELEMENT_H
#define GAME_AGUIPICTUREELEMENT_H

#include "toshi/T2GUIPolygon.h"

// An element with a picture in it (0xBC bytes). Only its destructor is left
// in the game. Code in game/AGUIPictureElement.cpp.
class AGUIPictureElement : public T2GUIElement {
public:
    virtual ~AGUIPictureElement();

    T2GUIPolygon m_oPicture; // 0x54
};

#endif
