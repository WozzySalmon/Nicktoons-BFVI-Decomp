#ifndef GAME_TUNK7F0748AC_H
#define GAME_TUNK7F0748AC_H

#include "game/TUnk7F18BD34.h"

class AXYZViewportManager;

// Draws a line around each of the four viewports (0x5C bytes). Code in
// game/Unk7F0748AC.cpp.
class TUnk7F0748AC : public TUnk7F18BD34 {
public:
    TUnk7F0748AC(AXYZViewportManager *a_pViewports);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    AXYZViewportManager *m_pViewports; // 0x54
    TINT m_iUnk58;                     // 0x58
};

#endif
