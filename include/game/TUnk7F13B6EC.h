#ifndef GAME_TUNK7F13B6EC_H
#define GAME_TUNK7F13B6EC_H

#include "toshi/Defines.h"

class TUnk800AD588;

class TUnk7F13B6EC {
public:
    void Unk7F13BA4C(TINT a_iIndex);
    TUINT16 Unk7F13BA64(TINT a_iIndex);
    void Unk7F13BC4C(TFLOAT a_fDelta);
    void Unk7F13BC6C(TFLOAT a_fDelta) __asm__("fn_7F13BC6C");
    // Copy the values at 0x4 from and to a_pOther (TNULL: the main one).
    void Unk7F13B8E4() __asm__("fn_7F13B8E4");
    void Unk7F13B924(TUnk800AD588 *a_pOther) __asm__("fn_7F13B924");
    void Unk7F13B96C() __asm__("fn_7F13B96C");
    void Unk7F13B994() __asm__("fn_7F13B994");
    void Unk7F13B9BC() __asm__("fn_7F13B9BC");
    void Unk7F13B9EC(TUnk800AD588 *a_pOther) __asm__("fn_7F13B9EC");
    void Unk7F13BA24() __asm__("fn_7F13BA24");
    TINT Unk7F13BB6C(TINT a_iValue) __asm__("fn_7F13BB6C");

    TUINT8 m_aUnk[4];
    TUINT8 m_aUnk4[0xb0];
    TUINT8 m_aUnkB4[0xb0];
    TUINT8 m_aUnk164[0x20c];
    TUINT16 m_au16Unk370[4];
    TUINT8 m_aUnk378[0xc];
};

#endif
