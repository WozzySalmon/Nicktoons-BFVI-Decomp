#ifndef GAME_AGUIROTATEANIMATION_H
#define GAME_AGUIROTATEANIMATION_H

#include "game/AAnimatedValue.h"
#include "game/AGUIAnimation.h"

// An animation that turns GUI elements round (0x88 bytes). Code in
// game/AGUIRotateAnimation.cpp.
class AGUIRotateAnimation : public AGUIAnimation {
public:
    AGUIRotateAnimation();
    virtual ~AGUIRotateAnimation();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();
    // Starts with these settings, for one more element (or TNULL).
    virtual void Start(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement, TBOOL a_bForwards, TFLOAT a_fUnused80);

    void Init();
    static void GetDefaults(AAnimatedValueSettings &a_rSettings, TBOOL &a_rbForwards, TFLOAT &a_rfUnused);

    AAnimatedValue m_oValue;  // 0x34: in turns
    TBOOL m_bForwards;      // 0x78
    TBOOL m_bRemoveScale;   // 0x7C: makes the element's transform new each time
    TFLOAT m_fUnused80;        // 0x80
    TFLOAT m_fUnused84;        // 0x84
};

#endif
