#ifndef GAME_TUNK7F0683D0_H
#define GAME_TUNK7F0683D0_H

#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F067E14.h"
#include "game/TUnk7F07347C.h"
#include "game/TUnk7F18DF4C.h"

// How the text of a button looks (0x3C bytes).
struct TUnk7F0683D0Style {
    TINT m_iFont;                    // 0x0: of Unk7F066560
    TFLOAT m_afHighlightedColour[3]; // 0x4
    TFLOAT m_afPressedColour[3];     // 0x10
    TFLOAT m_afColour[3];            // 0x1C
    TFLOAT m_afSelectedColour[3];    // 0x28
    TFLOAT m_fMarginX;               // 0x34: between the text and the frame
    TFLOAT m_fMarginY;               // 0x38
};

// A button with a text: an entry of a menu's list or a button of the AI
// network editor (0x364 bytes). Code in game/Unk7F068314.cpp.
class TUnk7F0683D0 : public TUnk7F07347C {
public:
    typedef void (*t_Callback)(TUnk7F0683D0 *a_pButton, void *a_pUserData);

    // m_uiFlags210
    enum {
        FLAG210_Highlighted = 1,
        FLAG210_Down = 2,     // while the pointer holds the button down
        FLAG210_Selected = 4,
        FLAG210_Locked = 8    // the pads' buttons don't press it
    };

    // m_iState
    enum {
        STATE_Wait,    // for the pads' buttons to be released
        STATE_Ready,
        STATE_Pressed
    };

    TUnk7F0683D0();
    TUnk7F0683D0(const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F0683D0Style *a_pTextStyle);
    virtual ~TUnk7F0683D0();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetStyle(const TUnk7F07347CStyle *a_pStyle);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled); // FALSE for an empty save slot
    virtual TBOOL IsPressed();
    virtual void Release();
    virtual void SetLocked(TBOOL a_bLocked);

    void Init();
    void SetTextStyle(const TUnk7F0683D0Style *a_pStyle);
    // Also sets the size.
    void SetText(const TWCHAR *a_wszText);
    // The colour changes unless the text has been pressed, or if a_bForce.
    void SetHighlighted(TBOOL a_bHighlighted, TBOOL a_bForce);
    void ResetColour();
    void InitAnimation();
    void UpdateScale(TFLOAT a_fDeltaTime);

    void SetCallback(t_Callback a_pfnCallback, void *a_pUserData) TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    void SetFlag210(TUINT a_uiFlag, TBOOL a_bSet) TSTRIPPED;

    const TUnk7F0683D0Style *m_pTextStyle; // 0xD8
    TUnk7F18BD34 m_oContent;               // 0xDC: what grows and shrinks: the text
    TUnk7F18BD34 m_oUnderlineArea;         // 0x130
    TUnk7F18DF4C m_oText;                  // 0x184
    t_Callback m_pfnCallback;              // 0x200: called when it is pressed
    void *m_pUserData;                     // 0x204
    const TWCHAR *m_wszText;               // 0x208
    T2GUIFont *m_pFont;                    // 0x20C
    TUINT m_uiFlags210;                    // 0x210
    TINT m_iState;                         // 0x214
    TBOOL m_bNotPressed;                   // 0x218
    TUnk7F0677D4 m_oScale;                 // 0x21C
    TUnk7F067E14 m_oUnderline;             // 0x260
};

inline void TUnk7F0683D0::SetCallback(t_Callback a_pfnCallback, void *a_pUserData)
{
    m_pUserData = a_pUserData;
    m_pfnCallback = a_pfnCallback;
}

inline TBOOL TUnk7F0683D0::IsFlagged(TUINT a_uiFlag) const
{
    return (m_uiFlags210 & a_uiFlag) != 0;
}

inline void TUnk7F0683D0::SetFlag210(TUINT a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiFlags210 |= a_uiFlag;
    else
        m_uiFlags210 &= ~a_uiFlag;
}

#endif
