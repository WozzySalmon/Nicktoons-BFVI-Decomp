#ifndef GAME_AGUITEXT_H
#define GAME_AGUITEXT_H

#include "game/GUIStyles.h"
#include "game/AGUIFadeAnimation.h"
#include "game/AGUIScaleAnimation.h"
#include "toshi/T2GUITextBox.h"

// A text that can fade and change its size (0x174 bytes). Code in
// game/AGUIText.cpp.
class AGUIText : public T2GUITextBox {
public:
    // m_uiAnimFlags
    enum {
        ANIMFLAG_Fades = 1,
        ANIMFLAG_Scales = 4,
        ANIMFLAG_Animated = 0x20
    };

    AGUIText();
    AGUIText(const AGUITextStyle *a_pStyle);
    virtual ~AGUIText();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Takes the font, the width and the scale from the style.
    void ApplyStyle();
    void ShowText(const TWCHAR *a_wszText, TBOOL a_bApplyStyle);
    void PlayFade(TBOOL a_bPlaying);
    void PlayScaling(TBOOL a_bPlaying);
    void SetAnimFlag(TUINT32 a_uiFlag, TBOOL a_bSet);
    void SetStyle(const AGUITextStyle *a_pStyle);
    void ResetColour();
    void StartFade(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);
    void StartScaling(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);

    TBOOL HasAnimFlag(TUINT8 a_uiFlag) const TSTRIPPED;

    const AGUITextStyle *m_pStyle; // 0x7C
    AGUIFadeAnimation m_oFade;              // 0x80
    AGUIScaleAnimation m_oScaling;           // 0xF8
    TUINT8 m_uiAnimFlags;              // 0x170
};

inline TBOOL AGUIText::HasAnimFlag(TUINT8 a_uiFlag) const { return (m_uiAnimFlags & a_uiFlag) != 0; }

#endif
