#ifndef GAME_AENTITYPARAMS_H
#define GAME_AENTITYPARAMS_H

#include "toshi/Defines.h"

class TMatrix44;
class TVector4;

// An entity in a level's data file (0x28 bytes): its class, where it is, and
// its properties by name. Code in game/GetValue.cpp.
class AEntityParams {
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

    TBOOL GetValue(TINT *a_pOut, const TCHAR *a_szName);
    // Like the ones below, for values that may be missing.
    TBOOL GetInt(TINT *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C908C");
    TBOOL GetBool(TBOOL *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C90CC");
    TBOOL GetFloat(TFLOAT *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C90AC");
    TBOOL GetValue(TFLOAT *a_pOut, const TCHAR *a_szName);
    TBOOL Unk7F0C8EF8(TBOOL *a_pOut, const TCHAR *a_szName);
    TBOOL GetVector(TVector4 *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C90EC");
    TBOOL GetValue(TVector4 *a_pOut, const TCHAR *a_szName);
    TBOOL GetString(const TCHAR **a_ppOut, const TCHAR *a_szName) __asm__("fn_7F0C91C0");
    TBOOL GetValue(const TCHAR **a_ppOut, const TCHAR *a_szName);

    const TCHAR *m_szClass;       // 0x0
    TINT m_iCount;                // 0x4
    TEntry *m_pEntries;           // 0x8
    const TMatrix44 *m_pMatrix;   // 0xc
    const TVector4 *m_pvHalfSize; // 0x10
    TINT m_iID;                   // 0x14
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
