#ifndef GAME_AGUIFADEANIMATION_H
#define GAME_AGUIFADEANIMATION_H

#include "game/AAnimatedValue.h"
#include "game/AGUIAnimation.h"

// An animation that fades GUI elements (0x78 bytes). Code in
// game/AGUIFadeAnimation.cpp.
class AGUIFadeAnimation : public AGUIAnimation {
public:
    AGUIFadeAnimation();
    virtual ~AGUIFadeAnimation();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();
    // Starts with these settings, for one more element (or TNULL).
    virtual void Start(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);

    AAnimatedValue m_oValue; // 0x34
};

#endif
