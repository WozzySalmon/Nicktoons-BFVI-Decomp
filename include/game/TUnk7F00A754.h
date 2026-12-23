#ifndef GAME_TUNK7F00A754_H
#define GAME_TUNK7F00A754_H

#include "game/TUnk80135098.h"

struct TUnk7F00A754 {
    TUINT8 m_aUnk[0x490];
    TUINT32 m_uiFlags490;

    TBOOL IsFlagged(TUINT32 a_uiFlag) const { return (m_uiFlags490 & a_uiFlag) != 0; }

    void Unk7F00D180(TINT a_iA) __asm__("fn_7F00D180");
    TINT Unk7F00D258(TUnk80135098::TUnk138 *a_pController) __asm__("fn_7F00D258");
    void Unk7F00D2D4(TINT a_iA, TUnk80135098::TUnk138 *a_pController) __asm__("fn_7F00D2D4");
    void Unk7F00CE40(TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD, TINT a_iE) __asm__("fn_7F00CE40");
    void Unk7F00D440(TINT a_iUnk) __asm__("fn_7F00D440");
};

#endif
