#ifndef GAME_TUNK7F065C84_H
#define GAME_TUNK7F065C84_H

#include "game/TUnk7F18BD34.h"

// A GUI element that shows a picture.
class TUnk7F065C84 : public TUnk7F18BD34 {
public:
    TUnk7F065C84() __asm__("fn_7F065C84");
    virtual ~TUnk7F065C84();

    void Unk7F065D24(const TCHAR *a_szName, TINT a_iFlag) __asm__("fn_7F065D24");
    void Unk7F065DAC() __asm__("fn_7F065DAC");

    TINT GetUnk74() const { return m_iUnk74; }

    TUINT8 m_aUnk54[0x74 - 0x54];
    TINT m_iUnk74; // 0x74: 0 until a picture is asked for?
    TUINT8 m_aUnk78[0xF8 - 0x78];
};

#endif
