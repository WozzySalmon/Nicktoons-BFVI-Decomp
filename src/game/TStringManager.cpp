// Unit 0x7F16FA2C: TStringManager, as in Nicktoons Unite!.
#include <new>
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include <string.h>

// The C library functions used here (in main.dol's .text).
extern "C" {
int atoi(const char *a_szString) __asm__("fn_80008310");
TWCHAR *fn_800097DC(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc) __asm__("fn_800097DC");
TWCHAR *fn_800098D4(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength) __asm__("fn_800098D4");
TINT fn_80008228(TCHAR *a_szString, const TCHAR *a_szFormat, va_list a_vArgs) __asm__("fn_80008228");
TINT fn_80008284(TWCHAR *a_wszString, const TWCHAR *a_wszFormat, va_list a_vArgs) __asm__("fn_80008284");
}

extern "C" {
TINT fn_80009784(const TWCHAR *a_wszA, const TWCHAR *a_wszB);                 // wcscmp
TINT fn_8000986C(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength); // wcsncmp
TINT fn_80009834(const TWCHAR *a_wszString);                                 // wcslen
}

// In src/game/StringFunctionsGC.cpp: the case-insensitive wcsncmp and wcscmp, and the
// integer to text conversion.
TINT CompareNoCase16(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength) __asm__("CompareNoCase16__FPCUsT0Ui");
TINT CompareNoCase16(const TWCHAR *a_wszA, const TWCHAR *a_wszB) __asm__("CompareNoCase16__FPCUsT0");
TCHAR *IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix) __asm__("IntToString__FiPci");

// newlib's ctype table.
extern const TCHAR g_aucCharTypes[];

// The file's .rodata has "True" and "False" after "bad_alloc", and nothing uses
// them. An inline function that is never emitted still writes its strings.
static inline const TCHAR *BoolToString(TBOOL a_bValue)
{
    return a_bValue ? "True" : "False";
}

TStringPools *TStringPools::ms_pInstance = TNULL;

static inline const TINT &MinRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}


TStringPools::TStringPools()
{
    ms_pInstance = this;
    m_pString8Pool = TNULL;
    m_pString16Pool = TNULL;
}

TStringPools::~TStringPools()
{
    ms_pInstance = TNULL;
}

TBOOL TStringPools::Create()
{
    new TStringPools;
    return TTRUE;
}

void TStringPools::Destroy()
{
    delete ms_pInstance;
}

TINT TStringManager::String8Compare(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength)
{
    return a_iLength != -1 ? strncmp(a_szA, a_szB, a_iLength) : strcmp(a_szA, a_szB);
}

TINT TStringManager::String8CompareNoCase(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength)
{
    return a_iLength != -1 ? strnicmp(a_szA, a_szB, a_iLength) : stricmp(a_szA, a_szB);
}

TCHAR *TStringManager::String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iLength)
{
    return a_iLength == -1 ? strcpy(a_szDst, a_szSrc) : strncpy(a_szDst, a_szSrc, a_iLength);
}

TINT TStringManager::String8Length(const TCHAR *a_szString)
{
    return strlen(a_szString);
}

const TCHAR *TStringManager::String8FindChar(const TCHAR *a_szString, TCHAR a_cChar)
{
    TCHAR cChar;
    while ((cChar = *a_szString) != '\0') {
        if (cChar == a_cChar)
            return a_szString;
        a_szString++;
    }
    return TNULL;
}

TINT TStringManager::String8Format(TCHAR *a_szString, const TCHAR *a_szFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TINT iResult = fn_80008228(a_szString, a_szFormat, vArgs);
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String8Format(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TINT iResult = fn_80008228(a_szString, a_szFormat, vArgs);
    a_szString[a_iSize - 1] = '\0';
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String8FormatV(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, va_list a_vArgs)
{
    TINT iResult = fn_80008228(a_szString, a_szFormat, a_vArgs);
    a_szString[a_iSize - 1] = '\0';
    return iResult;
}

const TCHAR *TStringManager::String8FindString(const TCHAR *a_szString, const TCHAR *a_szFind)
{
    return strstr(a_szString, a_szFind);
}

TCHAR *TStringManager::String8IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix)
{
    return IntToString(a_iValue, a_szString, a_iRadix);
}

TCHAR TStringManager::CharToLower(TINT a_iChar)
{
    if (*(g_aucCharTypes + (TUINT)a_iChar) & 1)
        a_iChar += 0x20;
    return a_iChar;
}

void TStringManager::String8ToLowerCase(TCHAR *a_szString)
{
    while (*a_szString != '\0') {
        *a_szString = (TCHAR)CharToLower(*a_szString);
        a_szString++;
    }
}

TINT TStringManager::String8ToInt(const TCHAR *a_szString)
{
    return atoi(a_szString);
}

TINT TStringManager::String16Compare(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength)
{
    return a_iLength != -1 ? fn_8000986C(a_wszA, a_wszB, a_iLength) : fn_80009784(a_wszA, a_wszB);
}

TINT TStringManager::String16CompareNoCase(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength)
{
    return a_iLength != -1 ? CompareNoCase16(a_wszA, a_wszB, a_iLength) : CompareNoCase16(a_wszA, a_wszB);
}

TWCHAR *TStringManager::String16Copy(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength)
{
    return a_iLength != -1 ? fn_800098D4(a_wszDst, a_wszSrc, a_iLength) : fn_800097DC(a_wszDst, a_wszSrc);
}

TWCHAR *TStringManager::String16CopySafe(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iLength = String16Length(a_wszSrc);
    TINT iMax = a_iSize - 1;
    TINT iCount = MinRef(iLength, iMax);
    fn_800098D4(a_wszDst, a_wszSrc, iCount);
    a_wszDst[iCount] = 0;
    return a_wszDst;
}

TINT TStringManager::String16Length(const TWCHAR *a_wszString)
{
    TINT iLength;
    if (a_wszString != TNULL)
        iLength = fn_80009834(a_wszString);
    else
        iLength = 0;
    return iLength;
}

TINT TStringManager::String16Format(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_wszFormat);
    TINT iResult = String16FormatV(a_wszString, a_iSize, a_wszFormat, vArgs);
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String16FormatV(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, va_list a_vArgs)
{
    if (*a_wszFormat == '%') {
        TWCHAR wszFormat[0x401];
        TWCHAR wszBuffer[0x401];
        wszFormat[0] = ' ';
        fn_800097DC(wszFormat + 1, a_wszFormat);
        TINT iResult = fn_80008284(wszBuffer, wszFormat, a_vArgs);
        fn_800097DC(a_wszString, wszBuffer + 1);
        return iResult;
    }
    return fn_80008284(a_wszString, a_wszFormat, a_vArgs);
}

TWCHAR *TStringManager::StringCharToUnicode(TWCHAR *a_wszDst, const TCHAR *a_szSrc, TINT a_iLength)
{
    TINT iLength = String8Length(a_szSrc);
    if (a_iLength > iLength || a_iLength == -1)
        a_iLength = iLength;

    TINT i;
    for (i = 0; i < a_iLength; i++)
        a_wszDst[i] = (TUINT8)a_szSrc[i];

    a_wszDst[i] = 0;
    return a_wszDst;
}

TCHAR *TStringManager::StringUnicodeToChar(TCHAR *a_szDst, const TWCHAR *a_wszSrc, TINT a_iLength)
{
    TINT iLength = String16Length(a_wszSrc);
    if (a_iLength > iLength || a_iLength == -1)
        a_iLength = iLength;

    TINT i;
    for (i = 0; i < a_iLength; i++)
        a_szDst[i] = a_wszSrc[i];

    a_szDst[i] = 0;
    return a_szDst;
}
