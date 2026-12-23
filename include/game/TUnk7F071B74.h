#ifndef GAME_TUNK7F071B74_H
#define GAME_TUNK7F071B74_H

#include "game/TUnk7F06F378.h"
#include "game/TUnk7F070970.h"
#include "game/TUnk7F18DF4C.h"

// How a text looks.
struct TUnk7F071B74Style {
    TINT m_iFont;         // 0x0: of Unk7F066560
    TFLOAT m_afColour[3]; // 0x4
    TFLOAT m_fWidth;      // 0x10: a part of the screen's, or -1 for what the text needs
    TFLOAT m_fScale;      // 0x14
};

// A text that can fade and change its size (0x174 bytes). Code in
// game/Unk7F071B74.cpp.
class TUnk7F071B74 : public TUnk7F18DF4C {
public:
    // m_uiFlags170
    enum {
        FLAG170_Fades = 1,
        FLAG170_Scales = 4,
        FLAG170_Animated = 0x20
    };

    TUnk7F071B74();
    TUnk7F071B74(const TUnk7F071B74Style *a_pStyle);
    virtual ~TUnk7F071B74();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Takes the font, the width and the scale from the style.
    void ApplyStyle();
    void ShowText(const TWCHAR *a_wszText, TBOOL a_bApplyStyle);
    void PlayFade(TBOOL a_bPlaying);
    void PlayScaling(TBOOL a_bPlaying);
    void SetFlag170(TUINT32 a_uiFlag, TBOOL a_bSet);
    void SetStyle(const TUnk7F071B74Style *a_pStyle);
    void ResetColour();
    void StartFade(const TUnk7F0676F4 &a_rcSettings, TUnk7F18BD34 *a_pElement);
    void StartScaling(const TUnk7F0676F4 &a_rcSettings, TUnk7F18BD34 *a_pElement);

    TBOOL IsFlag170(TUINT8 a_uiFlag) const TSTRIPPED;

    const TUnk7F071B74Style *m_pStyle; // 0x7C
    TUnk7F06F378 m_oFade;              // 0x80
    TUnk7F070970 m_oScaling;           // 0xF8
    TUINT8 m_uiFlags170;               // 0x170
};

inline TBOOL TUnk7F071B74::IsFlag170(TUINT8 a_uiFlag) const { return (m_uiFlags170 & a_uiFlag) != 0; }

#endif
