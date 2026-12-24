#ifndef GAME_AGUICIRCLINGPICTURES_H
#define GAME_AGUICIRCLINGPICTURES_H

#include "game/AGUIPictureElement.h"

// Two pictures that go round in circles, one each way (0x1E4 bytes). The
// constructor isn't left in the game. Code in game/AGUICirclingPictures.cpp.
class AGUICirclingPictures : public T2GUIElement {
public:
    virtual ~AGUICirclingPictures();
    virtual void Tick(TFLOAT a_fDeltaTime);

    AGUIPictureElement m_oPicture1; // 0x54
    TFLOAT m_fRadius1;        // 0x110
    TFLOAT m_fSpeed1;         // 0x114
    TFLOAT m_fAngle1;         // 0x118
    AGUIPictureElement m_oPicture2; // 0x11C
    TFLOAT m_fRadius2;        // 0x1D8
    TFLOAT m_fSpeed2;         // 0x1DC
    TFLOAT m_fAngle2;         // 0x1E0
};

#endif
