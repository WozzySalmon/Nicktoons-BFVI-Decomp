// Seeded unit game/Unk7F0FE0AC.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/T2DList.h"
#include "toshi/TMath.h"
#include "game/TUnk7F12385CPair.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk7F090D4C.h"
#include "game/TUnk7F10E30CEntry.h"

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

extern TINT lbl_800CDD60[] __asm__("lbl_800CDD60");
extern TINT lbl_800CDD6C[] __asm__("lbl_800CDD6C");
extern TINT lbl_800CDD78[] __asm__("lbl_800CDD78");

void fn_7F0FEDF0(TINT a_iValue, TINT a_iIndex) __asm__("fn_7F0FEDF0");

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
        TUnk7F090D4C::GetSingleton()->Unk7F0912A0(m_pUnk10);
}

void TUnk7F10E30CEntry::Unk7F0FE770(TFLOAT a_fDelta)
{
    if (m_fUnk104 > 0.0f) {
        m_fUnk104 -= a_fDelta;
        if (m_fUnk104 <= 0.0f)
            TUnk7F090D4C::GetSingleton()->Unk7F091164(m_pUnk10, TUnk7F090D4C::TYPE_SPEEDBOOST);
    }
    if (m_fUnk110 > 0.0f) {
        m_fUnk110 -= a_fDelta;
        if (m_fUnk110 <= 0.0f)
            TUnk7F090D4C::GetSingleton()->Unk7F091164(m_pUnk10, TUnk7F090D4C::TYPE_DAMAGEBOOST);
    }
    if (m_fUnk118 > 0.0f) {
        m_fUnk118 -= a_fDelta;
        if (m_fUnk118 <= 0.0f)
            TUnk7F090D4C::GetSingleton()->Unk7F091164(m_pUnk10, TUnk7F090D4C::TYPE_INVULNERABILITY);
    }
    if (m_fUnk11C > 0.0f)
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
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pUnk10, TUnk7F090D4C::TYPE_DAMAGEBOOSTPICKUP);
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pUnk10, TUnk7F090D4C::TYPE_DAMAGEBOOST);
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
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pUnk10, TUnk7F090D4C::TYPE_SPEEDBOOSTPICKUP);
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pUnk10, TUnk7F090D4C::TYPE_SPEEDBOOST);
}

void TUnk7F10E30CEntry::Unk7F0FED84()
{
    m_fUnk1C = TMath::Min(m_fUnk1C, Unk7F0FED50());
}

void TUnk7F10E30CEntry::Unk7F0FEBB0(TFLOAT a_fUnk)
{
    m_iUnk18 = lbl_80135580->m_iUnk04;
    m_fUnk118 = a_fUnk;
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pUnk10, TUnk7F090D4C::TYPE_INVULNERABILITYPICKUP);
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pUnk10, TUnk7F090D4C::TYPE_INVULNERABILITY);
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
    if (m_fUnk104 > 0.0f) {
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
