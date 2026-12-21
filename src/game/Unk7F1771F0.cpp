// Unit 0x7F1771F0: TString16 + TString8 (ported from Nicktoons Unite).
// Remaining functions in this unit are still original bytes until matched.

#include <new>
#include "toshi/T2Allocator.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TMemory.h"
#include "toshi/TFifo.h"
#include "toshi/TStringManager.h"
#include "toshi/TThread.h"
#include "toshi/TUtil.h"
#include <stdarg.h>
#include <string.h>

class T2GlobalAllocator : public T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize);
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual void Free(void *a_pMem);
    virtual TUINT GetUsedSize() const;
    virtual TUINT GetCapacity() const;
    virtual TBOOL CanAllocate(TUINT a_uiSize) const;
    virtual void *TryMalloc(TUINT a_uiSize);
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment);
};

extern T2GlobalAllocator lbl_80136388;
extern TCHAR lbl_801356E8[4];
extern T2Allocator *(*lbl_801356EC)();

// TString16's empty string and its allocator callback (starts as
// GetDefaultAllocatorCB).
extern TWCHAR lbl_801356E0[2];
extern T2Allocator *(*lbl_801356E4)();

// SN's C library (main.dol): wcschr, wcslen, wcsncpy.
extern "C" TINT fn_80009834(const TWCHAR *a_wszString);
extern "C" TWCHAR *fn_800098D4(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength);

// Frees with the string's allocator, or TFree without one. Written out at each
// use: an inline function evaluates its argument once, before the test.
#define TSTRING16_FREE(PTR)            \
    if (m_pAllocator)                  \
        m_pAllocator->Free(PTR);       \
    else                               \
        TFree(PTR)

T2Allocator *TString16::GetDefaultAllocatorCB()
{
    return &lbl_80136388;
}

T2Allocator *TString16::GetAllocator()
{
    return lbl_801356E4();
}

TString16::TString16(T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801356E0;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator;
    AllocBuffer(0, TTRUE);
}

TString16::TString16(TINT a_iLength, T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801356E0;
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
            m_pBuffer = lbl_801356E0;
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
    m_pBuffer = lbl_801356E0;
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
    fn_800098D4(strResult.m_pBuffer, m_pBuffer + a_iFirst, a_iCount);
    strResult.m_pBuffer[a_iCount] = 0;
    return strResult;
}

void TString16::Copy(const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iSrcLen = a_wszSrc ? fn_80009834(a_wszSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        fn_800098D4(m_pBuffer, a_wszSrc, a_iSize);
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
        fn_800098D4(m_pBuffer, a_rSrc.m_pBuffer, a_iSize);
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

T2Allocator *TString8::GetDefaultAllocatorCB()
{
    return &lbl_80136388;
}

T2Allocator *TString8::GetAllocator()
{
    return lbl_801356EC();
}

TString8::TString8(T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801356E8;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    AllocBuffer(0, TTRUE);
}

TString8::TString8(TINT a_iLength, T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801356E8;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    AllocBuffer(a_iLength, TTRUE);
}

TString8::TString8(const TCHAR *a_szSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    Reset();
    Copy(a_szSrc, -1);
}

TString8::TString8(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    Reset();
    Copy(a_wszSrc, -1);
}

TString8::TString8(const TString8 &a_rSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    Reset();
    Copy(a_rSrc, -1);
}

TString8::~TString8()
{
    FreeBuffer();
}

TBOOL TString8::AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory)
{
    TBOOL bAllocated;
    TINT iLength = Length();

    if (a_iLength == iLength) {
        bAllocated = TFALSE;
    } else {
        if (a_iLength == 0) {
            if (a_bFreeMemory == TTRUE) {
                m_pAllocator->Free(m_pBuffer);
            }
            m_pBuffer = lbl_801356E8;
            m_iExcessLen = 0;
            bAllocated = TTRUE;
        } else {
            TINT iExcessLen = iLength + m_iExcessLen - a_iLength;

            if (iExcessLen < 0 || iExcessLen > 0xFF) {
                if (iLength > 0 && a_bFreeMemory == TTRUE) {
                    m_pAllocator->Free(m_pBuffer);
                }
                m_pBuffer = (TCHAR *)m_pAllocator->Malloc(a_iLength + 1);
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
        m_pBuffer[0] = '\0';
    }
    return bAllocated;
}

void TString8::FreeBuffer()
{
    if (Length() > 0) {
        m_pAllocator->Free(m_pBuffer);
        m_pBuffer = TNULL;
    }
    Reset();
}

void TString8::Reset()
{
    m_pBuffer = lbl_801356E8;
    m_iStrLen = 0;
    m_iExcessLen = 0;
}

const TCHAR *TString8::GetString(TINT a_iIndex) const
{
    if (!IsIndexValid(a_iIndex)) {
        return TNULL;
    }
    return &m_pBuffer[a_iIndex];
}

TBOOL TString8::IsIndexValid(TINT a_iIndex) const
{
    return a_iIndex <= Length() && a_iIndex >= 0;
}

TString8 TString8::Mid(TINT a_iFirst, TINT a_iCount) const
{
    if (a_iFirst < 0) {
        a_iFirst = 0;
    } else if (a_iFirst >= Length()) {
        return TString8();
    }

    if (a_iCount < 0 || a_iFirst + a_iCount > Length()) {
        a_iCount = Length() - a_iFirst;
    }

    TString8 strResult(a_iCount);
    TUtil::MemCopy(strResult.m_pBuffer, m_pBuffer + a_iFirst, a_iCount);
    strResult.m_pBuffer[a_iCount] = '\0';
    return strResult;
}

void TString8::Copy(const TCHAR *a_szSrc, TINT a_iSize)
{
    if (m_pBuffer != a_szSrc) {
        TINT iSrcLen = a_szSrc ? TStringManager::String8Length(a_szSrc) : 0;

        if (a_iSize > iSrcLen || a_iSize == -1) {
            a_iSize = iSrcLen;
        }

        AllocBuffer(a_iSize, TTRUE);
        TUtil::MemCopy(m_pBuffer, a_szSrc, a_iSize);
        m_pBuffer[a_iSize] = '\0';
    }
}

void TString8::Copy(const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iSrcLen = a_wszSrc ? TStringManager::String16Length(a_wszSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_wszSrc) {
        TStringManager::StringUnicodeToChar(m_pBuffer, a_wszSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = '\0';
}

void TString8::Copy(const TString8 &a_rSrc, TINT a_iSize)
{
    if (this != &a_rSrc) {
        if (a_iSize > a_rSrc.Length() || a_iSize == -1) {
            a_iSize = a_rSrc.Length();
        }

        AllocBuffer(a_iSize, TTRUE);
        TUtil::MemCopy(m_pBuffer, a_rSrc.m_pBuffer, a_iSize);
        m_pBuffer[a_iSize] = '\0';
    }
}

TString8 &TString8::Format(const TCHAR *a_szFormat, ...)
{
    TCHAR szBuffer[0x400];
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TStringManager::String8FormatV(szBuffer, sizeof(szBuffer), a_szFormat, vArgs);
    Copy(szBuffer, -1);
    return *this;
}

TINT TString8::Compare(const TCHAR *a_szString, TINT a_iLength) const
{
    if (a_iLength == -1) {
        return strcmp(m_pBuffer, a_szString);
    }
    return strncmp(m_pBuffer, a_szString, a_iLength);
}

TINT TString8::CompareNoCase(const TCHAR *a_szString, TINT a_iLength) const
{
    if (a_iLength == -1) {
        return stricmp(m_pBuffer, a_szString);
    }
    return strnicmp(m_pBuffer, a_szString, a_iLength);
}

TString8 &TString8::Concat(const TString8 &a_rString, TINT a_iSize)
{
    if (a_iSize > a_rString.Length() || a_iSize == -1) {
        a_iSize = a_rString.Length();
    }

    TINT iOldLength = Length();
    TCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String8Copy(m_pBuffer + iOldLength, a_rString.m_pBuffer, a_iSize);
    m_pBuffer[iNewLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
    return *this;
}

TString8 &TString8::Concat(const TCHAR *a_szString, TINT a_iSize)
{
    TINT iLength = TStringManager::String8Length(a_szString);

    if (a_iSize > iLength || a_iSize == -1) {
        a_iSize = iLength;
    }

    TINT iOldLength = Length();
    TCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String8Copy(m_pBuffer + iOldLength, a_szString, a_iSize);
    m_pBuffer[iNewLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
    return *this;
}

TString8 &TString8::Remove(TINT a_iFirst, TINT a_iCount)
{
    TINT iOldLength = Length();
    TCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength - a_iCount;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, a_iFirst);
        TStringManager::String8Copy(m_pBuffer + a_iFirst, pOldString + a_iFirst + a_iCount, iNewLength - a_iFirst);
    } else {
        TStringManager::String8Copy(m_pBuffer + a_iFirst, m_pBuffer + a_iFirst + a_iCount, iNewLength - a_iFirst);
    }
    m_pBuffer[iNewLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
    return *this;
}

// An empty function. The game calls it with a TString8 right after Format (a
// debug print compiled out?); its name and arguments are unknown.
void Unk7F2A0A54(const TString8 &a_rString) __asm__("fn_7F178400");
void Unk7F2A0A54(const TString8 &a_rString)
{
}

TINT TString8::Find(const TCHAR *a_szFind, TINT a_iPos) const
{
    if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TCHAR *pFound = strstr(m_pBuffer + a_iPos, a_szFind);
    return pFound ? pFound - m_pBuffer : -1;
}

TINT TString8::Find(TCHAR a_cFind, TINT a_iPos) const
{
    if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TCHAR *pFound = strchr(m_pBuffer + a_iPos, a_cFind);
    return pFound ? pFound - m_pBuffer : -1;
}

TINT TString8::FindReverse(TCHAR a_cFind, TINT a_iPos) const
{
    if (a_iPos == -1) {
        a_iPos = Length();
    } else if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TCHAR *pBuffer = m_pBuffer;
    for (; a_iPos >= 0; a_iPos--) {
        if (pBuffer[a_iPos] == a_cFind) {
            return a_iPos;
        }
    }
    return -1;
}

TString8 &TString8::MakeUpper()
{
    if (m_pBuffer) {
        strupr(m_pBuffer);
    }
    return *this;
}

TString8 &TString8::MakeLower()
{
    if (m_pBuffer) {
        strlwr(m_pBuffer);
    }
    return *this;
}

void TString8::Truncate(TINT a_iLength)
{
    TINT iOldLength = Length();
    if (a_iLength > iOldLength) {
        a_iLength = iOldLength;
    }

    TCHAR *pOldString = m_pBuffer;
    TBOOL bAllocated = AllocBuffer(a_iLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, a_iLength);
    }
    m_pBuffer[a_iLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
}

TString8::operator const TCHAR *() const
{
    return m_pBuffer;
}

const TCHAR &TString8::operator[](TINT a_iIndex) const
{
    return m_pBuffer[a_iIndex];
}

TCHAR &TString8::operator[](TINT a_iIndex)
{
    return m_pBuffer[a_iIndex];
}

TString8 &TString8::operator=(const TString8 &a_rSrc)
{
    Copy(a_rSrc, -1);
    return *this;
}

TString8 &TString8::operator=(const TCHAR *a_szSrc)
{
    Copy(a_szSrc, -1);
    return *this;
}

TString8 *TString8::operator+=(const TString8 &a_rString)
{
    Concat(a_rString, -1);
    return this;
}

TString8 *TString8::operator+=(const TCHAR *a_szString)
{
    Concat(a_szString, -1);
    return this;
}

TString8 TString8::operator+(const TString8 &a_rString) const
{
    TString8 strResult(*this);
    strResult += a_rString;
    return strResult;
}

TString8 TString8::operator+(const TCHAR *a_szString) const
{
    TString8 strResult(*this);
    TString8 strString(a_szString);
    strResult += strString;
    return strResult;
}

TString8 operator+(const TCHAR *a_szString, const TString8 &a_rString)
{
    TString8 strResult(a_szString);
    strResult += a_rString;
    return strResult;
}

TBOOL TString8::operator==(const TString8 &a_rString) const
{
    return Compare(a_rString, -1) == 0;
}

TBOOL TString8::operator==(const TCHAR *a_szString) const
{
    return Compare(a_szString, -1) == 0;
}

extern "C" void fn_80017FB4(TMutex *a_pMutex); // OSLockMutex
extern "C" TBOOL fn_800181C8(TMutex *a_pMutex); // OSTryLockMutex

TBOOL TMutex::Lock(TUINT a_uiFlags)
{
    TBOOL bLocked;

    if (a_uiFlags & FLAG_NO_WAIT) {
        bLocked = fn_800181C8(this);
    } else {
        fn_80017FB4(this);
        bLocked = TTRUE;
    }
    return bLocked != TFALSE;
}

TBOOL TGenericFifo::Create(TCHAR *a_pBuffer, TINT a_iMaxItems, TINT a_iItemSize)
{
    m_iItemSize = a_iItemSize;
    m_iMaxItems = a_iMaxItems;
    m_pDataBegin = a_pBuffer;
    m_pDataEnd = a_pBuffer + a_iItemSize * a_iMaxItems;
    m_pDataPopCursor = a_pBuffer;
    m_pDataPushCursor = a_pBuffer;
    m_semNumFreeItems.Create(a_iMaxItems, a_iMaxItems);
    m_semNumUsedItems.Create(0, m_iMaxItems);
    m_oMutex.Create();
    return TTRUE;
}

// The OS wrappers. The Nintendo SDK functions (main.dol) keep their address
// names.
struct OSAlarm;
// The bus clock, which the SDK keeps at 0x800000F8.
// Declared without a size so that it isn't reached through r13.
extern "C" TUINT __OSBusClock[];
extern "C" TINT fn_8001AC80(OSThread *a_pThread, TINT a_iPriority); // OSSetThreadPriority
extern "C" TINT fn_8001A4DC(OSThread *a_pThread); // OSCancelThread
extern "C" OSThread *fn_80019C3C(); // OSGetCurrentThread
extern "C" TINT fn_8001A698(OSThread *a_pThread); // OSResumeThread

TBOOL TThread::Destroy()
{
    TThreadManager::ms_pSingleton->RemoveThread(this);
    m_hThreadHnd = TNULL;
    fn_8001A4DC((OSThread *)m_oThread);
    return TTRUE;
}

void TThread::ExitCurrent()
{
    Exit(TThreadManager::ms_pSingleton->FindThread(fn_80019C3C()));
}

void TThread::Exit(TThread *a_pThread)
{
    TThreadManager::ms_pSingleton->RemoveThread(a_pThread);
    a_pThread->m_hThreadHnd = TNULL;
    fn_8001A4DC((OSThread *)a_pThread->m_oThread);
}

struct TThreadSleepAlarm {
    TUINT m_oAlarm[0x28 / 4];
    OSThread *m_pThread;
};

void TThreadSleepAlarmHandler(OSAlarm *a_pAlarm, void *a_pContext)
{
    fn_8001A698(((TThreadSleepAlarm *)a_pAlarm)->m_pThread);
}

TBOOL TThread::SetPriority(TINT a_iPriority)
{
    return SetPriority(m_oThread, a_iPriority);
}

TBOOL TThread::SetPriority(void *a_hThreadHnd, TINT a_iPriority)
{
    if (fn_8001AC80((OSThread *)a_hThreadHnd, a_iPriority) == 0)
        return TFALSE;
    return TTRUE;
}

void TThreadManager::Create()
{
    ms_pSingleton = this;
    m_oMutex.Create();
}

void TThreadManager::Delete()
{
    m_oMutex.Destroy();
    ms_pSingleton = TNULL;
}

TThreadManager *TThreadManager::ms_pSingleton;
TThreadManager g_oThreadManager __asm__("lbl_800D00C0");
