#ifndef GAME_TUNK7F0B070C_H
#define GAME_TUNK7F0B070C_H

#include "toshi/Defines.h"

// What can be bought with pickups. Code in game/Unk7F0AE88C.cpp.
class TUnk7F0B070C {
public:
    struct Entry {
        const TCHAR *m_aszUnk[5];
        TINT m_iUnk14;
        TINT m_iUnk18;
    };

    TUnk7F0B070C();
    ~TUnk7F0B070C();
    TBOOL Unk7F0B08A0(TINT a_iIndex) __asm__("fn_7F0B08A0");
    TINT Unk7F0B09C0(TINT a_iIndex) __asm__("fn_7F0B09C0");
    void Unk7F0B0C28() __asm__("fn_7F0B0C28");
    void Unk7F0B08B8(TINT a_iIndex, TBOOL a_bValue) __asm__("fn_7F0B08B8");
    TBOOL Unk7F0B08FC(TINT a_iIndex) __asm__("fn_7F0B08FC");
    TINT Unk7F0B095C(TINT a_iIndex) __asm__("fn_7F0B095C");
    TINT Unk7F0B098C(TINT a_iIndex) __asm__("fn_7F0B098C");
    TINT Unk7F0B09D0(TINT a_iValue) __asm__("fn_7F0B09D0");
    TBOOL Unk7F0B0A08(const TCHAR *a_szFile) __asm__("fn_7F0B0A08");
    const TCHAR *Unk7F0B0BAC(const TCHAR *a_szPath) __asm__("fn_7F0B0BAC");
    const TCHAR *Unk7F0B0B0C(const TCHAR *a_szPath) __asm__("fn_7F0B0B0C");

    TUINT8 m_aUnk00[4];
    TBOOL m_bUnk04;
    Entry m_aEntries[6];
};

extern TUnk7F0B070C *lbl_80135504 __asm__("lbl_80135504");

#endif
