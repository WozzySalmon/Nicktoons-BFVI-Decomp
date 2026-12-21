// Seeded unit game/Unk7F0FE0AC.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/T2DList.h"
#include "toshi/TMath.h"

struct TUnk7F0FE0ACSub {
    TUINT8 m_aPad[0x78];
    TINT m_iUnk78;
};

class TUnk7F12385CPair {
public:
    void *m_pUnk0;
    void *m_pUnk4;

    TBOOL IsValid() const
    {
        TBOOL bValid = TTRUE;
        if (m_pUnk0 == TNULL)
            bValid = TFALSE;
        return bValid;
    }
};

struct TUnk80135580 {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x30];
    TFLOAT m_fUnk38;
    TFLOAT m_fUnk3C;
    TFLOAT m_fUnk40;
    TFLOAT m_fUnk44;
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
};

extern TUnk80135580 *lbl_80135580 __asm__("lbl_80135580");

struct TUnk801354FC {
    TUINT8 m_aUnk00[0x50];
    TINT m_iUnk50;
};

extern TUnk801354FC *lbl_801354FC __asm__("lbl_801354FC");

class TUnk7F005200 {
public:
    TINT Unk7F00A454(TINT a_iIndex) __asm__("Unk7F00A454__12TUnk80135098i");
    void Unk7F00A444(TINT a_iIndex, TINT a_iValue) __asm__("Unk7F00A444__12TUnk80135098ii");
};

extern TUnk7F005200 *lbl_80135098 __asm__("lbl_80135098");

TINT fn_7F00AA0C(void *a_pUnk) __asm__("fn_7F00AA0C");
TFLOAT fn_7F0FE5D0() __asm__("fn_7F0FE5D0");

struct TUnk801355B4Inner {
    TUINT8 m_aUnk00[0x94];
    TFLOAT m_fUnk94;
};

struct TUnk801355B4 {
    TUINT8 m_aUnk00[0x10];
    TUnk801355B4Inner *m_pUnk10;
};

extern TUnk801355B4 *lbl_801355B4 __asm__("lbl_801355B4");

class TUnk8013531C {
public:
    void Unk7F090FCC(void *a_pUnk, TINT a_iArg) __asm__("fn_7F090FCC");
    void Unk7F091164(void *a_pObj, TINT a_iArg) __asm__("fn_7F091164");
    void Unk7F0912A0(void *a_pObj) __asm__("fn_7F0912A0");
};

extern TUnk8013531C *lbl_8013531C __asm__("lbl_8013531C");

extern TINT lbl_800CDD60[] __asm__("lbl_800CDD60");
extern TINT lbl_800CDD6C[] __asm__("lbl_800CDD6C");
extern TINT lbl_800CDD78[] __asm__("lbl_800CDD78");

void fn_7F0FEDF0(TINT a_iValue, TINT a_iIndex) __asm__("fn_7F0FEDF0");

class TUnk7F10C694 {
public:
    ~TUnk7F10C694();

    TINT m_iCount;
    TUINT8 m_aUnk04[0x0C];
    TUINT8 m_aUnk10[0x60];
    void *m_pOwner;
};

class TUnk7F165750 {
public:
    ~TUnk7F165750();

    TUINT8 m_aUnk[0x40];
};

class TUnk7F10E30CEntry : public T2DList<TUnk7F10E30CEntry>::Node {
public:
    ~TUnk7F10E30CEntry();

    void Unk7F0FE978() __asm__("fn_7F0FE978");
    void Unk7F0FE318() __asm__("fn_7F0FE318");
    void Unk7F0FE384(TINT a_iDelta) __asm__("fn_7F0FE384");
    void Unk7F0FE770(TFLOAT a_fDelta) __asm__("fn_7F0FE770");
    void Unk7F0FE990(TINT a_iDelta) __asm__("fn_7F0FE990");
    TFLOAT Unk7F0FED50() __asm__("fn_7F0FED50");
    TFLOAT Unk7F0FEB64() __asm__("fn_7F0FEB64");
    void Unk7F0FEB14(TFLOAT a_fA, TFLOAT a_fB) __asm__("fn_7F0FEB14");
    void Unk7F0FEC08(TFLOAT a_fUnk) __asm__("fn_7F0FEC08");
    void Unk7F0FED1C(const TUnk7F12385CPair &a_rcPair) __asm__("fn_7F0FED1C");
    void Unk7F0FE354() __asm__("fn_7F0FE354");
    void Unk7F0FEC44() __asm__("fn_7F0FEC44");
    void Unk7F0FEA50(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC) __asm__("fn_7F0FEA50");
    void Unk7F0FED84() __asm__("fn_7F0FED84");
    void Unk7F0FEBB0(TFLOAT a_fUnk) __asm__("fn_7F0FEBB0");
    void Unk7F0FE470() __asm__("fn_7F0FE470");
    TFLOAT Unk7F0FEAA4() __asm__("fn_7F0FEAA4");
    void Unk7F0FE55C(TFLOAT a_fUnk) __asm__("fn_7F0FE55C");
    void Unk7F0FECA8(TINT a_iValue) __asm__("fn_7F0FECA8");
    void Unk7F0FE4D8() __asm__("fn_7F0FE4D8");
    void Unk7F0FE9CC(TINT a_iValue) __asm__("fn_7F0FE9CC");

    TUnk7F12385CPair m_oPair;
    void *m_pUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x0C];
    TUnk7F10C694 m_oUnk30;
    TUINT8 m_aUnkA4[0x0C];
    TUnk7F0FE0ACSub *m_pUnkB0;
    TUINT8 m_aUnkB4[0x0C];
    TUnk7F165750 m_oUnkC0;
    TINT m_iUnk100;
    TFLOAT m_fUnk104;
    TFLOAT m_fUnk108;
    TFLOAT m_fUnk10C;
    TFLOAT m_fUnk110;
    TFLOAT m_fUnk114;
    TFLOAT m_fUnk118;
    TFLOAT m_fUnk11C;
    TINT m_iUnk120;
    TINT m_iUnk124;
    TINT m_iUnk128;
    TUINT8 m_aUnk12C[4];
};

void TUnk7F10E30CEntry::Unk7F0FE978()
{
    if (m_pUnkB0)
        m_pUnkB0->m_iUnk78 = 1;
}

TUnk7F10E30CEntry::~TUnk7F10E30CEntry()
{
}

void TUnk7F10E30CEntry::Unk7F0FE384(TINT a_iDelta)
{
    if (m_fUnk118 > 0.0f)
        return;
    m_iUnk18 = TMath::Max(m_iUnk18 - a_iDelta, 0);
    TFLOAT fUnk1C = m_fUnk1C + (TFLOAT)a_iDelta * lbl_80135580->m_fUnk44;
    m_fUnk1C = TMath::Min(fUnk1C, Unk7F0FED50());
    if (m_iUnk18 <= 0)
        lbl_8013531C->Unk7F0912A0(m_pUnk10);
}

void TUnk7F10E30CEntry::Unk7F0FE770(TFLOAT a_fDelta)
{
    if (!(m_fUnk104 <= 0.0f)) {
        m_fUnk104 -= a_fDelta;
        if (!(m_fUnk104 > 0.0f))
            lbl_8013531C->Unk7F091164(m_pUnk10, 2);
    }
    if (!(m_fUnk110 <= 0.0f)) {
        m_fUnk110 -= a_fDelta;
        if (!(m_fUnk110 > 0.0f))
            lbl_8013531C->Unk7F091164(m_pUnk10, 3);
    }
    if (!(m_fUnk118 <= 0.0f)) {
        m_fUnk118 -= a_fDelta;
        if (!(m_fUnk118 > 0.0f))
            lbl_8013531C->Unk7F091164(m_pUnk10, 4);
    }
    if (!(m_fUnk11C <= 0.0f))
        m_fUnk11C -= a_fDelta;
}

void TUnk7F10E30CEntry::Unk7F0FE318()
{
    m_iUnk18 = lbl_80135580->m_iUnk04;
    m_fUnk1C = Unk7F0FED50();
}

void TUnk7F10E30CEntry::Unk7F0FE990(TINT a_iDelta)
{
    m_iUnk18 = TMath::Min(m_iUnk18 + a_iDelta, lbl_80135580->m_iUnk04);
}

TFLOAT TUnk7F10E30CEntry::Unk7F0FED50()
{
    if (lbl_800CDD78[0] == 1)
        return lbl_80135580->m_fUnk38 + 1.0f;
    return lbl_80135580->m_fUnk38;
}

TFLOAT TUnk7F10E30CEntry::Unk7F0FEB64()
{
    if (lbl_800CDD60[0] == 1)
        return lbl_801355B4->m_pUnk10->m_fUnk94;
    if (m_fUnk110 <= 0.0f)
        return 1.0f;
    return m_fUnk114;
}

void TUnk7F10E30CEntry::Unk7F0FEB14(TFLOAT a_fA, TFLOAT a_fB)
{
    m_fUnk110 = a_fA;
    m_fUnk114 = a_fB;
    lbl_8013531C->Unk7F090FCC(m_pUnk10, 6);
    lbl_8013531C->Unk7F090FCC(m_pUnk10, 3);
}

void TUnk7F10E30CEntry::Unk7F0FEC08(TFLOAT a_fUnk)
{
    Unk7F0FE354();
    m_fUnk11C = a_fUnk;
}

void TUnk7F10E30CEntry::Unk7F0FED1C(const TUnk7F12385CPair &a_rcPair)
{
    m_oPair = a_rcPair;
    Unk7F0FEC44();
}

void TUnk7F10E30CEntry::Unk7F0FEA50(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC)
{
    m_fUnk104 = a_fA;
    m_fUnk108 = a_fB;
    m_fUnk10C = a_fC;
    lbl_8013531C->Unk7F090FCC(m_pUnk10, 5);
    lbl_8013531C->Unk7F090FCC(m_pUnk10, 2);
}

void TUnk7F10E30CEntry::Unk7F0FED84()
{
    m_fUnk1C = TMath::Min(m_fUnk1C, Unk7F0FED50());
}

void TUnk7F10E30CEntry::Unk7F0FEBB0(TFLOAT a_fUnk)
{
    m_iUnk18 = lbl_80135580->m_iUnk04;
    m_fUnk118 = a_fUnk;
    lbl_8013531C->Unk7F090FCC(m_pUnk10, 7);
    lbl_8013531C->Unk7F090FCC(m_pUnk10, 4);
}

void TUnk7F10E30CEntry::Unk7F0FEC44()
{
    if (m_oPair.IsValid() == TTRUE)
        Unk7F0FECA8(lbl_80135098->Unk7F00A454(fn_7F00AA0C(m_oPair.m_pUnk0)));
}

void TUnk7F10E30CEntry::Unk7F0FE470()
{
    m_fUnk1C = TMath::Min(m_fUnk1C + lbl_80135580->m_fUnk48, Unk7F0FED50());
}

TFLOAT TUnk7F10E30CEntry::Unk7F0FEAA4()
{
    if (!(m_fUnk104 <= 0.0f)) {
        TFLOAT fFactor = TMath::Min(1.0f, m_fUnk104 / m_fUnk108);
        return fFactor * (m_fUnk10C - 1.0f) + 1.0f;
    }
    return 1.0f;
}

void TUnk7F10E30CEntry::Unk7F0FE55C(TFLOAT a_fUnk)
{
    m_fUnk1C = TMath::Max(m_fUnk1C - a_fUnk * fn_7F0FE5D0(), 0.0f);
}

void TUnk7F10E30CEntry::Unk7F0FECA8(TINT a_iValue)
{
    lbl_80135098->Unk7F00A444(fn_7F00AA0C(m_oPair.m_pUnk0), a_iValue);
    if (a_iValue == 0) {
        m_iUnk124 = 0xe;
        m_iUnk120 = 0xd;
    } else if (a_iValue == 1) {
        m_iUnk124 = 0xd;
        m_iUnk120 = 0xe;
    }
}

void TUnk7F10E30CEntry::Unk7F0FE4D8()
{
    lbl_801354FC->m_iUnk50++;
    m_iUnk20++;
    m_fUnk1C = TMath::Min(m_fUnk1C + lbl_80135580->m_fUnk4C, Unk7F0FED50());
}

void TUnk7F10E30CEntry::Unk7F0FE9CC(TINT a_iValue)
{
    m_fUnk1C = TMath::Min(m_fUnk1C + (TFLOAT)a_iValue, Unk7F0FED50());
}

void Unk7F0FE918()
{
    fn_7F0FEDF0(lbl_800CDD6C[0] ^ 1, 3);
}

void Unk7F0FE948()
{
    fn_7F0FEDF0(lbl_800CDD78[0] ^ 1, 4);
}
