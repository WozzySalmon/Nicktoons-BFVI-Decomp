#ifndef GAME_AGUISCALEANIMATION_H
#define GAME_AGUISCALEANIMATION_H

#include "game/AAnimatedValue.h"
#include "game/AGUIAnimation.h"

// An animation that scales GUI elements (0x78 bytes). Code in
// game/AGUIScaleAnimation.cpp.
class AGUIScaleAnimation : public AGUIAnimation {
public:
    AGUIScaleAnimation();
    virtual ~AGUIScaleAnimation();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();
    // Starts with these settings, for one more element (or TNULL).
    virtual void Start(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);

    AAnimatedValue m_oValue; // 0x34
};

#endif
