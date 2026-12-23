#ifndef GAME_TUNK7F090298_H
#define GAME_TUNK7F090298_H

#include "toshi/TVector4.h"

class TUnk7F082750;

// The shadow under an enemy (0x2C bytes). Code in game/Unk7F08EB40.cpp.
class TUnk7F090298 {
public:
    TUnk7F090298(TBOOL a_bUnk, TFLOAT a_fUnk) __asm__("fn_7F090298");
    ~TUnk7F090298();
    // Puts it below the object, if it isn't hidden.
    void Unk7F09037C(const TVector4 &a_rcPosition, TUnk7F082750 *a_pObject, TBOOL a_bUnk) __asm__("fn_7F09037C");
    void Unk7F0903B4(const TVector4 &a_rcPosition, TUnk7F082750 *a_pObject, TBOOL a_bUnk) __asm__("fn_7F0903B4");

    void SetFlag2(TBOOL a_bUnk)
    {
        if (a_bUnk)
            m_ucFlags |= 2;
        else
            m_ucFlags &= ~2;
    }

    void SetFlag4(TBOOL a_bUnk)
    {
        if (a_bUnk)
            m_ucFlags |= 4;
        else
            m_ucFlags &= ~4;
    }

    TUINT8 m_aUnk00[0x20];
    TINT16 m_iUnk20;
    TUINT8 m_ucFlags; // 0x22: 2 visible, 4 hidden while the enemy fades
    TUINT8 m_aUnk23[0x9];
};

#endif
