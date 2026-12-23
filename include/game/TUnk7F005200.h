#ifndef GAME_TUNK7F005200_H
#define GAME_TUNK7F005200_H

#include "toshi/Defines.h"

class TTRB;

struct TUnk7F005200Pair;

class TUnk7F005200 {
public:
    void Unk7F0063A0(TTRB *a_pTRB, const TCHAR *a_szName) __asm__("fn_7F0063A0");
    void Unk7F00A444(TINT a_iIndex, TINT a_iValue) __asm__("Unk7F00A444__12TUnk80135098ii");
    TINT Unk7F00A454(TINT a_iIndex) __asm__("Unk7F00A454__12TUnk80135098i");
    void Unk7F005AE0(TUINT32 a_uiVal) __asm__("fn_7F005AE0");
    TBOOL Unk7F007DF8() __asm__("fn_7F007DF8");
    void Unk7F00A374(TINT a_iUnk) __asm__("Unk7F00A374__12TUnk80135098i");
    void Unk7F00A3B4(TINT a_iValue) __asm__("fn_7F00A3B4");
    void Unk7F00A3E4(TINT a_iValue) __asm__("fn_7F00A3E4");
    TUnk7F005200Pair *Unk7F00A484(TINT a_iId) __asm__("fn_7F00A484");
    TUINT8 m_aUnk00[8];
    TTRB *m_pUnk08;
    TUINT8 m_aUnk0C[0x20 - 0x0c];
    TTRB *m_pUnk20;
};

#endif
