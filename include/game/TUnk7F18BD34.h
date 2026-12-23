#ifndef GAME_TUNK7F18BD34_H
#define GAME_TUNK7F18BD34_H

#include "game/TUnk7F18BD34Node.h"

// A GUI element (0x54 bytes): a list node with a size at 0x3C.
class TUnk7F18BD34 : public TUnk7F18BD34Node {
public:
    TUnk7F18BD34() __asm__("fn_7F18BD34");
    virtual ~TUnk7F18BD34();

    void Unk7F18BE50(TUnk7F18BD34 *a_pNode) __asm__("fn_7F18BE50");
    void Unk7F18BD10() __asm__("fn_7F18BD10");
    void ClearUnk0C() { Unk7F18BD10(); m_iUnk0C = 0; }

    void Hide() { m_uiUnk48 &= ~1u; }
    void Show() { m_uiUnk48 |= 1; }
    // How it is placed in its parent.
    void SetAnchors(TINT a_iUnk34, TINT a_iUnk38)
    {
        m_iUnk34 = a_iUnk34;
        m_iUnk38 = a_iUnk38;
    }
    void SetColour(TUINT32 a_uiColour) { m_uiColour = a_uiColour; }
    void SetUnk50(TINT a_iUnk) { m_iUnk50 = a_iUnk; }

    TINT m_iUnk0C;      // 0xC
    // The position's part of the layout, at 0x10.
    struct TUnk10 {
        void Set(TFLOAT a_fUnk10, TFLOAT a_fUnk14)
        {
            m_fUnk10 = a_fUnk10;
            m_fUnk14 = a_fUnk14;
        }

        TUINT8 m_aUnk00[0x10];
        TFLOAT m_fUnk10;
        TFLOAT m_fUnk14;
    } m_oUnk10;
    TUINT8 m_aUnk28[0xC];
    TINT m_iUnk34;      // 0x34
    TINT m_iUnk38;      // 0x38
    TFLOAT m_fUnk3C;    // 0x3C
    TUINT8 m_aUnk40[4];
    TUINT32 m_uiColour; // 0x44
    TUINT32 m_uiUnk48;  // 0x48
    TUINT8 m_aUnk4C[4];
    TINT m_iUnk50;      // 0x50
};

#endif
