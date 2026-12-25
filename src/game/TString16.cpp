// Toshi's 16-bit string (OpenBarnyard's TString16.cpp).
#include <new>
#include "toshi/T2Allocator.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include <stdarg.h>
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// An empty string's buffer, and the callback that gives the allocator.
TWCHAR g_wszNullString[2] = { 0 };
T2Allocator *(*g_cbString16Allocator)() = TString16::GetDefaultAllocatorCB;

// SN's C library (main.dol): wcslen, wcsncpy.
extern "C" TINT wcslen(const TWCHAR *a_wszString) __asm__("fn_80009834");
extern "C" TWCHAR *wcsncpy(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength) __asm__("fn_800098D4");

// Frees with the string's allocator, or TFree without one. Written out at each
// use: an inline function evaluates its argument once, before the test.
#define TSTRING16_FREE(PTR)            \
    if (m_pAllocator)                  \
        m_pAllocator->Free(PTR);       \
    else                               \
        TFree(PTR)

T2Allocator *TString16::GetDefaultAllocatorCB()
{
    return &g_oGlobalAllocator;
}

T2Allocator *TString16::GetAllocator()
{
    return g_cbString16Allocator();
}

TString16::TString16(T2Allocator *a_pAllocator)
{
    m_pBuffer = g_wszNullString;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator;
    AllocBuffer(0, TTRUE);
}

TString16::TString16(TINT a_iLength, T2Allocator *a_pAllocator)
{
    m_pBuffer = g_wszNullString;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator;
    AllocBuffer(a_iLength, TTRUE);
}

TString16::TString16(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_wszSrc, -1);
}

TString16::TString16(const TCHAR *a_szSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_szSrc, -1);
}

TString16::TString16(const TString16 &a_rSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_rSrc, -1);
}

TString16::TString16(const TString8 &a_rSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_rSrc, -1);
}

TString16::~TString16()
{
    FreeBuffer();
}

TBOOL TString16::AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory)
{
    TBOOL bAllocated;
    TINT iLength = Length();

    if (a_iLength == iLength) {
        bAllocated = TFALSE;
    } else {
        if (a_iLength == 0) {
            if (a_bFreeMemory == TTRUE) {
                TSTRING16_FREE(m_pBuffer);
            }
            m_pBuffer = g_wszNullString;
            m_iExcessLen = 0;
            bAllocated = TTRUE;
        } else {
            TINT iExcessLen = iLength + m_iExcessLen - a_iLength;

            if (iExcessLen < 0 || iExcessLen > 0xFF) {
                if (iLength > 0 && a_bFreeMemory == TTRUE) {
                    TSTRING16_FREE(m_pBuffer);
                }
                if (m_pAllocator)
                    m_pBuffer = (TWCHAR *)m_pAllocator->Malloc((a_iLength + 1) * sizeof(TWCHAR));
                else
                    m_pBuffer = (TWCHAR *)TMalloc((a_iLength + 1) * sizeof(TWCHAR), TNULL, TNULL, -1);
                m_iExcessLen = 0;
                bAllocated = TTRUE;
            } else {
                m_iExcessLen = iExcessLen;
                bAllocated = TFALSE;
            }
        }
        m_iStrLen = a_iLength;
    }

    if (a_bFreeMemory == TTRUE) {
        m_pBuffer[0] = 0;
    }
    return bAllocated;
}

void TString16::FreeBuffer()
{
    if (Length() > 0) {
        if (m_pAllocator)
            m_pAllocator->Free(m_pBuffer);
        else
            TFree(m_pBuffer);
        m_pBuffer = TNULL;
    }
    Reset();
}

void TString16::Reset()
{
    m_pBuffer = g_wszNullString;
    m_iStrLen = 0;
    m_iExcessLen = 0;
}

const TWCHAR *TString16::GetString(TINT a_iIndex) const
{
    if (!IsIndexValid(a_iIndex)) {
        return TNULL;
    }
    return &m_pBuffer[a_iIndex];
}

TBOOL TString16::IsIndexValid(TINT a_iIndex) const
{
    return a_iIndex <= Length() && a_iIndex >= 0;
}

TString16 TString16::Mid(TINT a_iFirst, TINT a_iCount) const
{
    if (a_iFirst < 0) {
        a_iFirst = 0;
    } else if (a_iFirst >= Length()) {
        return TString16();
    }

    if (a_iCount < 0 || a_iFirst + a_iCount > Length()) {
        a_iCount = Length() - a_iFirst;
    }

    TString16 strResult(a_iCount);
    wcsncpy(strResult.m_pBuffer, m_pBuffer + a_iFirst, a_iCount);
    strResult.m_pBuffer[a_iCount] = 0;
    return strResult;
}

void TString16::Copy(const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iSrcLen = a_wszSrc ? wcslen(a_wszSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        wcsncpy(m_pBuffer, a_wszSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

void TString16::Copy(const TCHAR *a_szSrc, TINT a_iSize)
{
    TINT iSrcLen = a_szSrc ? strlen(a_szSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        TStringManager::StringCharToUnicode(m_pBuffer, a_szSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

void TString16::Copy(const TString16 &a_rSrc, TINT a_iSize)
{
    if (a_iSize < 0 || a_iSize > a_rSrc.Length()) {
        a_iSize = a_rSrc.Length();
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        wcsncpy(m_pBuffer, a_rSrc.m_pBuffer, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

void TString16::Copy(const TString8 &a_rSrc, TINT a_iSize)
{
    if (a_iSize > a_rSrc.Length() || a_iSize == -1) {
        a_iSize = a_rSrc.Length();
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        TStringManager::StringCharToUnicode(m_pBuffer, a_rSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

TString16 &TString16::Format(const TWCHAR *a_wszFormat, ...)
{
    TWCHAR wszBuffer[0x400];
    va_list vArgs;
    va_start(vArgs, a_wszFormat);
    TStringManager::String16FormatV(wszBuffer, 0x400, a_wszFormat, vArgs);
    Copy(wszBuffer, -1);
    return *this;
}

TString16 &TString16::Concat(const TString16 &a_rString, TINT a_iSize)
{
    if (a_iSize > a_rString.Length() || a_iSize == -1) {
        a_iSize = a_rString.Length();
    }

    TINT iOldLength = Length();
    TWCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String16Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String16Copy(m_pBuffer + iOldLength, a_rString.m_pBuffer, a_iSize);
    m_pBuffer[iNewLength] = 0;

    if (bAllocated == TTRUE && iOldLength > 0) {
        TSTRING16_FREE(pOldString);
    }
    return *this;
}

TString16 &TString16::Concat(const TWCHAR *a_wszString, TINT a_iSize)
{
    TINT iLength = TStringManager::String16Length(a_wszString);

    if (a_iSize > iLength || a_iSize == -1) {
        a_iSize = iLength;
    }

    TINT iOldLength = Length();
    TWCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String16Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String16Copy(m_pBuffer + iOldLength, a_wszString, a_iSize);
    m_pBuffer[iNewLength] = 0;

    if (bAllocated == TTRUE && iOldLength > 0) {
        TSTRING16_FREE(pOldString);
    }
    return *this;
}

TString16 &TString16::operator=(const TWCHAR *a_wszSrc)
{
    Copy(a_wszSrc, -1);
    return *this;
}

TString16 &TString16::operator=(const TCHAR *a_szSrc)
{
    Copy(a_szSrc, -1);
    return *this;
}

TString16 &TString16::operator+=(const TString16 &a_rString)
{
    Concat(a_rString, -1);
    return *this;
}

TString16 &TString16::operator+=(const TWCHAR *a_wszString)
{
    Concat(a_wszString, -1);
    return *this;
}
