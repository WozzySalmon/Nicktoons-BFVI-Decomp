#ifndef GAME_AGUIANIMATION_H
#define GAME_AGUIANIMATION_H

#include "toshi/T2Vector.h"

class T2GUIElement;

// An animation of up to ten GUI elements (0x34 bytes). Code in
// game/AGUIAnimation.cpp.
class AGUIAnimation {
public:
    AGUIAnimation(T2GUIElement *a_pElement);
    virtual ~AGUIAnimation();
    virtual void SetPlaying(TBOOL a_bPlaying) { m_bPlaying = a_bPlaying; }
    virtual void Update(TFLOAT a_fDeltaTime) {}
    virtual void Reset() {}

    // Adds an element unless it has it.
    void AddElement(T2GUIElement *a_pElement);
    T2GUIElement *GetElement(TINT a_iIndex);
    void RemoveElement(T2GUIElement *a_pElement);
    TBOOL IsPlaying() const TSTRIPPED;

    T2Vector<T2GUIElement *, 10> m_oElements; // 0x0
    TBOOL m_bPlaying;                         // 0x2C
};

inline TBOOL AGUIAnimation::IsPlaying() const { return m_bPlaying; }

#endif
