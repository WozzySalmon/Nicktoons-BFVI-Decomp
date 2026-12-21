// Seeded unit game/Unk7F0BE9A4.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/TString8.h"
#include "string.h"

class TUnk80136258 {
public:
    TUnk80136258() : m_fUnk00(0.05f) {}
    TFLOAT m_fUnk00;
};

static TUnk80136258 lbl_80136258 __asm__("lbl_80136258");

class TUnk7F0BE9A4 {
public:
    TUINT32 Unk7F0C1A90() const __asm__("fn_7F0C1A90");
    TBOOL Unk7F0BF3E0(TFLOAT a_fUnk) __asm__("fn_7F0BF3E0");
    void Unk7F0BF408(TFLOAT a_fDelta) __asm__("fn_7F0BF408");
    void Unk7F0C0690(TFLOAT a_fDelta) __asm__("fn_7F0C0690");
    void Unk7F0C1148(const TVector4 &a_rcVec) __asm__("fn_7F0C1148");
    void Unk7F0C1170(const TVector4 &a_rcVec) __asm__("fn_7F0C1170");

    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x1c];
    TVector4 m_oVec20;
    TVector4 m_oVec30;
    TUINT8 m_aUnk40[8];
    TINT m_iUnk48;
    TFLOAT m_fUnk4C;
};

TUINT32 TUnk7F0BE9A4::Unk7F0C1A90() const { return m_uiUnk00; }

TBOOL TUnk7F0BE9A4::Unk7F0BF3E0(TFLOAT a_fUnk)
{
    TBOOL bResult = TFALSE;
    if (m_iUnk48 != 0)
        bResult = (m_fUnk4C < a_fUnk);
    return bResult;
}

void TUnk7F0BE9A4::Unk7F0C0690(TFLOAT a_fDelta)
{
    Unk7F0BF408(a_fDelta);
}

void TUnk7F0BE9A4::Unk7F0C1148(const TVector4 &a_rcVec)
{
    m_oVec20 = a_rcVec;
}

void TUnk7F0BE9A4::Unk7F0C1170(const TVector4 &a_rcVec)
{
    m_oVec30 = a_rcVec;
    m_iUnk48 = 0;
}

class TUnk7F0C1BE8 {
public:
    bool Unk7F0C1D08(const TVector4 &a_rcVec) __asm__("fn_7F0C1D08");
    TBOOL Unk7F0C1D24(const TVector4 &a_rcVec) __asm__("fn_7F0C1D24");
    TBOOL Unk7F0C1D40(const TVector4 &a_rcVec) __asm__("fn_7F0C1D40");
};

bool TUnk7F0C1BE8::Unk7F0C1D08(const TVector4 &a_rcVec)
{
    return -a_rcVec.y < lbl_80136258.m_fUnk00;
}

TBOOL TUnk7F0C1BE8::Unk7F0C1D24(const TVector4 &a_rcVec)
{
    return -a_rcVec.y < lbl_80136258.m_fUnk00;
}

TBOOL TUnk7F0C1BE8::Unk7F0C1D40(const TVector4 &a_rcVec)
{
    return -a_rcVec.y < lbl_80136258.m_fUnk00;
}

class TUnk7F0C1B4C {
public:
    void Unk7F0C1BC0(const TString8 &a_rName) __asm__("fn_7F0C1BC0");

    TUINT8 m_aUnk00[8];
    TCHAR m_szName[0x40];
};

void TUnk7F0C1B4C::Unk7F0C1BC0(const TString8 &a_rName)
{
    strcpy(m_szName, a_rName.m_pBuffer);
}
