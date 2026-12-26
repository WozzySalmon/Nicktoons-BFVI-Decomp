#ifndef TOSHI_TSTRING8_H
#define TOSHI_TSTRING8_H

#include "toshi/Defines.h"

class T2Allocator;

// Toshi's 8-bit string (0xC bytes). Names as in OpenBarnyard. The code is in
// src/toshi/TString8.cpp, in the order of the declarations below.
class TString8 {
public:
    static T2Allocator *GetDefaultAllocatorCB();
    static T2Allocator *GetAllocator();

    TString8(T2Allocator *a_pAllocator = TNULL);
    TString8(TINT a_iLength, T2Allocator *a_pAllocator = TNULL);
    TString8(const TCHAR *a_szSrc, T2Allocator *a_pAllocator = TNULL);
    TString8(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator = TNULL) TSTRIPPED;
    TString8(const TString8 &a_rSrc, T2Allocator *a_pAllocator = TNULL);
    ~TString8();

    // Makes room for a_iLength characters. Returns TTRUE if it allocated a new
    // buffer.
    TBOOL AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory = TTRUE);
    void FreeBuffer();
    void Reset();
    const TCHAR *GetString(TINT a_iIndex = 0) const;
    TBOOL IsIndexValid(TINT a_iIndex) const;
    TString8 Mid(TINT a_iFirst, TINT a_iCount) const;
    // The first a_iCount characters (inline: the call is to Mid).
    TString8 Left(TINT a_iCount) const { return Mid(0, a_iCount); }

    void Copy(const TCHAR *a_szSrc, TINT a_iSize = -1);
    void Copy(const TWCHAR *a_wszSrc, TINT a_iSize = -1) TSTRIPPED;
    void Copy(const TString8 &a_rSrc, TINT a_iSize = -1);
    TString8 &Format(const TCHAR *a_szFormat, ...);

    TINT Compare(const TCHAR *a_szString, TINT a_iLength = -1) const;
    TINT CompareNoCase(const TCHAR *a_szString, TINT a_iLength = -1) const;

    TString8 &Concat(const TString8 &a_rString, TINT a_iSize = -1);
    TString8 &Concat(const TCHAR *a_szString, TINT a_iSize = -1);
    // Removes a_iCount characters from a_iFirst. Not in OpenBarnyard's TString8.
    TString8 &Remove(TINT a_iFirst, TINT a_iCount);

    // between Remove and Find, is an empty function. The game calls
    // it with a TString8 right after Format (a debug print compiled out?). Its
    // name and arguments are unknown: TString8.cpp defines it as a free
    // function under its address name.
    TINT Find(const TCHAR *a_szFind, TINT a_iPos = 0) const;
    TINT Find(TCHAR a_cFind, TINT a_iPos = 0) const;
    TINT FindReverse(TCHAR a_cFind, TINT a_iPos = -1) const;
    TString8 &MakeUpper() TSTRIPPED; // removed by the linker: nothing calls it
    TString8 &MakeLower();
    void Truncate(TINT a_iLength);

    // Always inlined (AVideoMenuState::OnRemoval keeps the string's address in
    // a register for it), so its real name is unknown.
    const TCHAR *GetBuffer() const { return m_pBuffer; }
    // The buffer, to change its characters (the name is a guess).
    TCHAR *GetWritableBuffer()
    {
        // DEADCODE: writing the pointer back changes nothing. operator[] and
        // MakeLower, the two that let the text be changed, only match with it: it
        // keeps this and the pointer in use for longer. Probably a step that made
        // sure the buffer may be written to, switched off in this build.
        TCHAR *pBuffer = m_pBuffer;
        m_pBuffer = pBuffer;
        return pBuffer;
    }
    TINT Length() const { return m_iStrLen; }
    TBOOL IsEmpty() const { return m_iStrLen == 0; }
    // The last a_iCount characters (inline: the call is to Mid). Toshi 2.0's
    // Right takes the first index instead. Defined after Length() so that
    // Length() is inlined into it.
    TString8 Right(TINT a_iCount) const { return Mid(Length() - a_iCount, a_iCount); }

    // These are at the end of the file, after Truncate. OpenBarnyard has them
    // inline in the class, but here other files call them out of line, and so do
    // the ones below (operator== calls the conversion operator), so they are
    // normal functions.
    operator const TCHAR *() const;
    const TCHAR &operator[](TINT a_iIndex) const;
    TCHAR &operator[](TINT a_iIndex);
    TString8 &operator=(const TString8 &a_rSrc);
    TString8 &operator=(const TCHAR *a_szSrc);
    TString8 *operator+=(const TString8 &a_rString);
    TString8 *operator+=(const TCHAR *a_szString);
    TString8 operator+(const TString8 &a_rString) const;
    TString8 operator+(const TCHAR *a_szString) const;
    friend TString8 operator+(const TCHAR *a_szString, const TString8 &a_rString) TSTRIPPED;
    TBOOL operator==(const TString8 &a_rString) const;
    TBOOL operator==(const TCHAR *a_szString) const;
    // The string as a number. The name is unknown.
    TINT ToInt() const;

    TCHAR *m_pBuffer;          // 0x0
    TINT m_iStrLen : 24;       // 0x4
    TUINT m_iExcessLen : 8;    // 0x7
    T2Allocator *m_pAllocator; // 0x8
};

#endif
