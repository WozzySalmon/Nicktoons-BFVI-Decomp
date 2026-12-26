#ifndef GAME_AVIEWPORTBORDERS_H
#define GAME_AVIEWPORTBORDERS_H

#include "toshi/T2GUIElement.h"

class AXYZViewportManager;

// Draws a line around each of the four viewports (0x5C bytes). Code in
// game/AViewportBorders.cpp.
class AViewportBorders : public T2GUIElement {
public:
    AViewportBorders(AXYZViewportManager *a_pViewports);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    AXYZViewportManager *m_pViewports; // 0x54
    TINT m_iUnused58;                     // 0x58
};

#endif
