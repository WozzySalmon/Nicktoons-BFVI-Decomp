#ifndef TOSHI_TSTRINGMANAGER_H
#define TOSHI_TSTRINGMANAGER_H

#include "toshi/Defines.h"
#include <stdarg.h>

class TPString8Pool;
class TPString16Pool;

// Holds the game's two string pools (0xC bytes; one instance), as in Nicktoons
// Unite!.
class TUnk80135688 {
public:
    TUnk80135688();
    ~TUnk80135688();

    // Creates the instance (returns TTRUE) and destroys it.
    static TBOOL Create();
    static void Destroy();

    static TUnk80135688 *ms_pInstance __asm__("lbl_80135688");

    TINT m_iUnk00;                   // 0x0: not used here
    TPString8Pool *m_pString8Pool;   // 0x4
    TPString16Pool *m_pString16Pool; // 0x8
};

// Toshi's string helpers (names as in OpenBarnyard / Nicktoons Unite!).
class TStringManager {
public:

    // strcmp, or strncmp when a_iLength isn't -1.
    static TINT String8Compare(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength = -1);
    // stricmp, or strnicmp when a_iLength isn't -1 (case-insensitive).
    static TINT String8CompareNoCase(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength = -1);
    static TINT String8ToInt(const TCHAR *a_szString); // fn_7F2961E4
    // strcpy, or strncpy when a_iLength isn't -1.
    static TCHAR *String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iLength = -1);
    // strchr: the first a_cChar in a_szString, or TNULL.
    static const TCHAR *String8FindChar(const TCHAR *a_szString, TCHAR a_cChar);
    // strstr.
    static const TCHAR *String8FindString(const TCHAR *a_szString, const TCHAR *a_szFind);
    static TINT String8Length(const TCHAR *a_szString);
    // vsprintf without a size; the caller's buffer is large enough.
    static TINT String8Format(TCHAR *a_szString, const TCHAR *a_szFormat, ...);
    // vsprintf into a_szString, then a 0 in its last byte (a_iSize - 1).
    static TINT String8Format(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, ...); // fn_7F296078
    // The same with a va_list.
    static TINT String8FormatV(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, va_list a_vArgs);
    // Writes a_iValue in base a_iRadix (10, 8 or 16) into a_szString.
    static TCHAR *String8IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix);
    // A hash of the text: hash * 5 + each character.
    static TINT String8Hash(const TCHAR *a_szString);
    // tolower.
    static TCHAR CharToLower(TINT a_iChar);
    static void String8ToLowerCase(TCHAR *a_szString);
    static TFLOAT String8ToFloat(const TCHAR *a_szString); // fn_7F296204, atof
    // wcscmp, or wcsncmp when a_iLength isn't -1.
    static TINT String16Compare(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength = -1); // fn_7F296228
    // The case-insensitive String16Compare.
    static TINT String16CompareNoCase(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength = -1); // fn_7F296258
    static TINT String16Length(const TWCHAR *a_wszString); // 0 for TNULL
    // The 16-bit String8Copy: wcscpy, or wcsncpy when a_iLength isn't -1.
    static TWCHAR *String16Copy(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength = -1);
    // Copies at most a_iSize - 1 characters and ends a_wszDst.
    static TWCHAR *String16CopySafe(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iSize); // fn_7F2962B8
    static TINT String16Format(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, ...);
    // vswprintf (a_iSize isn't used). A format that starts with '%' is
    // written with a space before it, and the space is taken off again.
    static TINT String16FormatV(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, va_list a_vArgs);
    // A copy in new memory (TMalloc) of a_iLength characters (all of them
    // for -1), with a 0 after them.
    static TWCHAR *String16Duplicate(const TWCHAR *a_wszString, TINT a_iLength);
    // Widens up to a_iLength characters (all of them for -1) and ends a_wszDst.
    static TWCHAR *StringCharToUnicode(TWCHAR *a_wszDst, const TCHAR *a_szSrc, TINT a_iLength); // fn_7F2964E8
    // Copies a_iLength characters, keeping the low byte of each.
    static TCHAR *StringUnicodeToChar(TCHAR *a_szDst, const TWCHAR *a_wszSrc, TINT a_iLength); // fn_7F29656C
};

#endif
