#ifndef GAME_TUNK7F004000_H
#define GAME_TUNK7F004000_H

#include "toshi/Defines.h"

class TUnk7F004000Array;
class TUnk7F0A7A5C;

class TUnk7F004000 {
public:
    void Unk7F004CA0(TINT a_iValue) __asm__("fn_7F004CA0");
    void Unk7F00412C(TBOOL a_bArg) __asm__("fn_7F00412C");
    void Unk7F004D68(TINT a_iArgc, TCHAR **a_pszArgv) __asm__("fn_7F004D68");
    TUINT32 Unk7F004FDC() const __asm__("fn_7F004FDC");

    TUINT8 m_aUnk00[0x28];
    TUnk7F004000Array *m_pArray;
    TUnk7F0A7A5C *m_pUnk2C;
    TINT m_iIndex;
    TUINT8 m_aUnk34[4];
    TINT m_iUnk38;
};

#endif
