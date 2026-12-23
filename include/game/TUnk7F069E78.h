#ifndef GAME_TUNK7F069E78_H
#define GAME_TUNK7F069E78_H

#include "toshi/Defines.h"

class TVector4;

class TUnk7F069E78 {
public:
    struct TEntry {
        const TCHAR *m_szName; // 0x0
        TINT m_iNameLength;    // 0x4
        TINT m_iType;          // 0x8
        union {
            TINT m_iValue;
            TFLOAT m_fValue;
            TBOOL m_bValue;
            const TCHAR *m_szValue;
            void *m_pValue;
        } m_uValue; // 0xc
    };

    TBOOL Unk7F0C8D90(TINT *a_pOut, const TCHAR *a_szName);
    // Like the ones below, for values that may be missing.
    TBOOL Unk7F0C908C(TINT *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C908C");
    TBOOL Unk7F0C90CC(TBOOL *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C90CC");
    TBOOL Unk7F0C90AC(TFLOAT *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C90AC");
    TBOOL Unk7F0C8E44(TFLOAT *a_pOut, const TCHAR *a_szName);
    TBOOL Unk7F0C8EF8(TBOOL *a_pOut, const TCHAR *a_szName);
    TBOOL Unk7F0C8FBC(TVector4 *a_pOut, const TCHAR *a_szName);
    TBOOL Unk7F0C91C0(const TCHAR **a_ppOut, const TCHAR *a_szName) __asm__("fn_7F0C91C0");
    TBOOL Unk7F0C910C(const TCHAR **a_ppOut, const TCHAR *a_szName);

private:
    TUINT8 m_aUnk00[4]; // 0x0
    TINT m_iCount;      // 0x4
    TEntry *m_pEntries; // 0x8
    TUINT8 m_aUnk0C[0xC]; // 0xc

public:
    // The IDs of the entities this one is linked to.
    TINT m_iNumLinks; // 0x18
    TINT *m_piLinks;  // 0x1c

    struct TPair {
        TINT m_iUnk0;
        TINT m_iUnk4;
    };

    TINT m_iPairCount;  // 0x20
    TPair *m_pPairs;    // 0x24
};

#endif
