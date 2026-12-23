#ifndef GAME_TUNK7F0683D0_H
#define GAME_TUNK7F0683D0_H

#include "game/TUnk7F18BD34.h"

// An entry of a menu's list of texts, or a button of the AI network editor
// (0x364 bytes).
class TUnk7F0683D0 : public TUnk7F18BD34 {
public:
    typedef void (*t_Callback)(TUnk7F0683D0 *a_pButton, void *a_pUserData);

    TUnk7F0683D0() __asm__("fn_7F068314");
    // The styles of the frame and of the text.
    TUnk7F0683D0(const void *a_pFrameStyle, const void *a_pTextStyle);
    virtual ~TUnk7F0683D0();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void UnkSlot21();
    virtual void SetEnabled(TBOOL a_bEnabled); // made-up name: FALSE for an empty save slot

    void Unk7F0685EC(void *a_pStyle) __asm__("fn_7F0685EC");
    void Unk7F068644(void *a_pStyle) __asm__("fn_7F068644");
    void Unk7F06867C(const void *a_pText) __asm__("fn_7F06867C");
    void Unk7F068848(TBOOL a_bUnk) __asm__("fn_7F068848");
    void Unk7F068A18() __asm__("fn_7F068A18");

    void SetCallback(t_Callback a_pfnCallback, void *a_pUserData) TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;

    TUINT8 m_aUnk54[0x200 - 0x54];
    t_Callback m_pfnCallback; // 0x200
    void *m_pUserData;        // 0x204
    const TWCHAR *m_wszText;  // 0x208
    void *m_pFont;            // 0x20C
    TUINT m_uiFlags210;       // 0x210: 2 while the pointer holds the button down
    TINT m_iUnk214; // 0x214
    TUINT8 m_aUnk218[0x364 - 0x218];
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

#endif
