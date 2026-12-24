#ifndef GAME_TUNK7F067CF4_H
#define GAME_TUNK7F067CF4_H

#include "game/TUnk7F072524.h"

// Two pictures that go round in circles, one each way (0x1E4 bytes). The
// constructor isn't left in the game. Code in game/Unk7F067CF4.cpp.
class TUnk7F067CF4 : public T2GUIElement {
public:
    virtual ~TUnk7F067CF4();
    virtual void Tick(TFLOAT a_fDeltaTime);

    TUnk7F072524 m_oPicture1; // 0x54
    TFLOAT m_fRadius1;        // 0x110
    TFLOAT m_fSpeed1;         // 0x114
    TFLOAT m_fAngle1;         // 0x118
    TUnk7F072524 m_oPicture2; // 0x11C
    TFLOAT m_fRadius2;        // 0x1D8
    TFLOAT m_fSpeed2;         // 0x1DC
    TFLOAT m_fAngle2;         // 0x1E0
};

#endif
