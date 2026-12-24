#ifndef GAME_AGUICOLOURANIMATION_H
#define GAME_AGUICOLOURANIMATION_H

#include "game/AAnimatedValue.h"
#include "game/AGUIAnimation.h"

// An animation that changes the colour of GUI elements (0x80 bytes). Code in
// game/AGUIColourAnimation.cpp.
class AGUIColourAnimation : public AGUIAnimation {
public:
    AGUIColourAnimation();
    virtual ~AGUIColourAnimation();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();

    void Start(T2GUIElement *a_pElement, TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime);
    void SetColours(TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime);

    TUINT32 m_uiFrom;      // 0x34
    TUINT32 m_uiTo;        // 0x38
    AAnimatedValue m_oValue; // 0x3C: how far the colour is from the first one
};

#endif
