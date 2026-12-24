#ifndef GAME_TUNK7F071360_H
#define GAME_TUNK7F071360_H

#include "game/GUIStyles.h"
#include "game/TUnk7F0703CC.h"

// A bar with a knob for a value from 0 to 1 (0x618 bytes). Code in
// game/Unk7F071360.cpp.
class TUnk7F071360 : public T2GUIElement {
public:
    TUnk7F071360();
    virtual ~TUnk7F071360();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);

    // Makes it of the style's pictures.
    void Create();
    void UpdateInput(TFLOAT a_fDeltaTime);
    // One step down (0) or up (1).
    void Step(TINT a_iDirection);
    void MoveKnob(TFLOAT a_fValue);
    void SetValue(TFLOAT a_fValue);
    void SetStyle(const TUnk7F071360Style *a_pStyle);

    TFLOAT GetValue() const TSTRIPPED;
    void SetSound(TBOOL a_bSound) TSTRIPPED;
    void SetActive(TBOOL a_bActive) TSTRIPPED;

    TUnk7F0703CC m_oLeft;              // 0x54
    TUnk7F0703CC m_oMiddle;            // 0x1C0
    TUnk7F0703CC m_oRight;             // 0x32C
    TUnk7F0703CC m_oKnob;              // 0x498
    TBOOL m_bActive;                   // 0x604
    const TUnk7F071360Style *m_pStyle; // 0x608
    TFLOAT m_fDelay;                   // 0x60C: until the pad counts again
    TFLOAT m_fValue;                   // 0x610
    TBOOL m_bSound;                    // 0x614
};

inline TFLOAT TUnk7F071360::GetValue() const { return m_fValue; }
inline void TUnk7F071360::SetActive(TBOOL a_bActive) { m_bActive = a_bActive; }
inline void TUnk7F071360::SetSound(TBOOL a_bSound) { m_bSound = a_bSound; }

#endif
