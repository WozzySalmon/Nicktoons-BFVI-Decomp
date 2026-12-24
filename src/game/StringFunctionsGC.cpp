// Unit 0x7F17910C-0x7F1792D0: the GameCube's versions of three Microsoft C
// library functions that Toshi's PC code calls (_wcsnicmp, _wcsicmp and
// _itoa: TStringManager calls them). Their real names and linkage aren't
// known, so they keep their address names.

#include <new>
#include "toshi/Defines.h"

extern "C" TINT fn_80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...); // sprintf

// A-Z to a-z; other characters stay as they are.
static inline TWCHAR ToLower16(TWCHAR a_wcChar)
{
    return (a_wcChar >= 'A' && a_wcChar <= 'Z') ? a_wcChar + ('a' - 'A') : a_wcChar;
}

TINT CompareNoCase16(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TUINT a_uiCount);
TINT CompareNoCase16(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TUINT a_uiCount)
{
    TWCHAR wcA = ToLower16(*a_wszA);
    TWCHAR wcB = ToLower16(*a_wszB);
    if (a_uiCount == 0)
        return 0;
    while (wcA == wcB && wcA != 0) {
        wcA = ToLower16(*a_wszA++);
        wcB = ToLower16(*a_wszB++);
        if (a_uiCount-- == 0)
            return 0;
    }
    return wcA - wcB;
}

TINT CompareNoCase16(const TWCHAR *a_wszA, const TWCHAR *a_wszB);
TINT CompareNoCase16(const TWCHAR *a_wszA, const TWCHAR *a_wszB)
{
    TWCHAR wcA = ToLower16(*a_wszA);
    TWCHAR wcB = ToLower16(*a_wszB);
    while (wcA == wcB && wcA != 0) {
        wcA = ToLower16(*a_wszA++);
        wcB = ToLower16(*a_wszB++);
    }
    return wcA - wcB;
}

TCHAR *IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix);
TCHAR *IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix)
{
    switch (a_iRadix) {
    case 8:
        fn_80007FF0(a_szString, "%o", a_iValue);
        break;
    case 10:
        fn_80007FF0(a_szString, "%d", a_iValue);
        break;
    case 16:
        fn_80007FF0(a_szString, "%x", a_iValue);
        break;
    }
    return a_szString;
}
