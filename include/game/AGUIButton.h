#ifndef GAME_AGUIBUTTON_H
#define GAME_AGUIBUTTON_H

#include "game/GUIStyles.h"
#include "game/AAnimatedValue.h"
#include "game/AGUIUnderline.h"
#include "game/AGUIFrame.h"
#include "toshi/T2GUITextBox.h"

// A button with a text: an entry of a menu's list or a button of the AI
// network editor (0x364 bytes). Code in game/AGUIButton.cpp.
class AGUIButton : public AGUIFrame {
public:
    typedef void (*t_Callback)(AGUIButton *a_pButton, void *a_pUserData);

    // m_uiButtonFlags
    enum {
        BUTTONFLAG_Highlighted = 1,
        BUTTONFLAG_Down = 2,  // while the pointer holds the button down
        BUTTONFLAG_Selected = 4,
        BUTTONFLAG_Locked = 8 // the pads' buttons don't press it
    };

    // m_iState
    enum {
        STATE_Wait,    // for the pads' buttons to be released
        STATE_Ready,
        STATE_Pressed
    };

    AGUIButton();
    AGUIButton(const AGUIFrameStyle *a_pFrameStyle, const AGUIButtonStyle *a_pTextStyle);
    virtual ~AGUIButton();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetStyle(const AGUIFrameStyle *a_pStyle);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled); // FALSE for an empty save slot
    virtual TBOOL IsPressed();
    virtual void Release();
    virtual void SetLocked(TBOOL a_bLocked);

    void Init();
    void SetTextStyle(const AGUIButtonStyle *a_pStyle);
    // Also sets the size.
    void SetText(const TWCHAR *a_wszText);
    // The colour changes unless the text has been pressed, or if a_bForce.
    void SetHighlighted(TBOOL a_bHighlighted, TBOOL a_bForce);
    void ResetColour();
    void InitAnimation();
    void UpdateScale(TFLOAT a_fDeltaTime);

    void SetCallback(t_Callback a_pfnCallback, void *a_pUserData) TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    void SetButtonFlag(TUINT a_uiFlag, TBOOL a_bSet) TSTRIPPED;

    const AGUIButtonStyle *m_pTextStyle; // 0xD8
    T2GUIElement m_oContent;               // 0xDC: what grows and shrinks: the text
    T2GUIElement m_oUnderlineArea;         // 0x130
    T2GUITextBox m_oText;                  // 0x184
    t_Callback m_pfnCallback;              // 0x200: called when it is pressed
    void *m_pUserData;                     // 0x204
    const TWCHAR *m_wszText;               // 0x208
    T2GUIFont *m_pFont;                    // 0x20C
    TUINT m_uiButtonFlags;                 // 0x210
    TINT m_iState;                         // 0x214
    TBOOL m_bNotPressed;                   // 0x218
    AAnimatedValue m_oScale;                 // 0x21C
    AGUIUnderline m_oUnderline;             // 0x260
};

inline void AGUIButton::SetCallback(t_Callback a_pfnCallback, void *a_pUserData)
{
    m_pUserData = a_pUserData;
    m_pfnCallback = a_pfnCallback;
}

inline TBOOL AGUIButton::IsFlagged(TUINT a_uiFlag) const
{
    return (m_uiButtonFlags & a_uiFlag) != 0;
}

inline void AGUIButton::SetButtonFlag(TUINT a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiButtonFlags |= a_uiFlag;
    else
        m_uiButtonFlags &= ~a_uiFlag;
}

#endif
