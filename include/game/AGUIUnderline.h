#ifndef GAME_AGUIUNDERLINE_H
#define GAME_AGUIUNDERLINE_H

#include "game/AGUIAnimatedPicture.h"

// The moving line under a chosen text button (0x104 bytes). Code in
// game/AGUIUnderline.cpp.
class AGUIUnderline : public AGUIAnimatedPicture {
public:
    AGUIUnderline();
    virtual ~AGUIUnderline();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void SetElement(T2GUIElement *a_pElement);

    T2GUIElement *m_pElement; // 0x100: it is as wide as this
};

#endif
