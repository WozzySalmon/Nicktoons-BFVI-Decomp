#ifndef GAME_AGUISLIDER_H
#define GAME_AGUISLIDER_H

#include "game/GUIStyles.h"
#include "game/AGUIPicture.h"

// A bar with a knob for a value from 0 to 1 (0x618 bytes). Code in
// game/AGUISlider.cpp.
class AGUISlider : public T2GUIElement {
public:
    // Step
    enum {
        STEP_Left,
        STEP_Right
    };

    AGUISlider();
    virtual ~AGUISlider();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);

    // Makes it of the style's pictures.
    void Create();
    void UpdateInput(TFLOAT a_fDeltaTime);
    // One step down (0) or up (1).
    void Step(TINT a_iDirection);
    void MoveKnob(TFLOAT a_fValue);
    void SetValue(TFLOAT a_fValue);
    void SetStyle(const AGUISliderStyle *a_pStyle);

    TFLOAT GetValue() const TSTRIPPED;
    void SetSound(TBOOL a_bSound) TSTRIPPED;
    void SetActive(TBOOL a_bActive) TSTRIPPED;

    AGUIPicture m_oLeft;              // 0x54
    AGUIPicture m_oMiddle;            // 0x1C0
    AGUIPicture m_oRight;             // 0x32C
    AGUIPicture m_oKnob;              // 0x498
    TBOOL m_bActive;                   // 0x604
    const AGUISliderStyle *m_pStyle; // 0x608
    TFLOAT m_fDelay;                   // 0x60C: until the pad counts again
    TFLOAT m_fValue;                   // 0x610
    TBOOL m_bSound;                    // 0x614
};

inline TFLOAT AGUISlider::GetValue() const { return m_fValue; }
inline void AGUISlider::SetActive(TBOOL a_bActive) { m_bActive = a_bActive; }
inline void AGUISlider::SetSound(TBOOL a_bSound) { m_bSound = a_bSound; }

#endif
