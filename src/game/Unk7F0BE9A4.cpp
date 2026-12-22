// Seeded unit game/Unk7F0BE9A4.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/AVisibleEntity.h"
#include "string.h"

class TUnk80136258 {
public:
    TUnk80136258() : m_fUnk00(0.05f) {}
    TFLOAT m_fUnk00;
};

static TUnk80136258 lbl_80136258 __asm__("lbl_80136258");

struct TUnk80135518 {
    TUINT32 m_uiUnk00;
    TFLOAT m_fUnk04;
    TVector4 *m_pVec08;
    TVector4 *m_pVec0C;
    TVector4 *m_pVec10;
    TVector4 *m_pVec14;
};

extern TUnk80135518 *lbl_80135518 __asm__("lbl_80135518");
extern const TCHAR lbl_8005720C[] __asm__("lbl_8005720C");
extern const TFLOAT lbl_80057280 __asm__("lbl_80057280");
extern const TFLOAT lbl_800572F0 __asm__("lbl_800572F0");
extern TTRB *lbl_8013551C __asm__("lbl_8013551C");

class TUnk7F0BE9A4 {
public:
    AVisibleEntity *Unk7F0C1A90() const __asm__("fn_7F0C1A90");
    TBOOL Unk7F0BF3E0(TFLOAT a_fUnk) __asm__("fn_7F0BF3E0");
    void Unk7F0BF408(TFLOAT a_fDelta) __asm__("fn_7F0BF408");
    void Unk7F0C0690(TFLOAT a_fDelta) __asm__("fn_7F0C0690");
    void Unk7F0C1148(const TVector4 &a_rcVec) __asm__("fn_7F0C1148");
    void Unk7F0C1170(const TVector4 &a_rcVec) __asm__("fn_7F0C1170");
    TFLOAT Unk7F0C1214() __asm__("fn_7F0C1214");
    void Unk7F0C11A0(const TVector4 &a_rcDirection, TBOOL a_bNormalise, TFLOAT a_fUnk2B0, TFLOAT a_fUnk2B4) __asm__("fn_7F0C11A0");
    void Unk7F0C000C(const TVector4 &a_rcVec) __asm__("fn_7F0C000C");

    AVisibleEntity *m_pOwner; // 0x0
    TUINT8 m_aUnk04[0x1c];
    TVector4 m_oVec20;
    TVector4 m_oVec30;
    TUINT8 m_aUnk40[8];
    TINT m_iUnk48;
    TFLOAT m_fUnk4C;
    TUINT8 m_aUnk50[0x230];
    TFLOAT m_fUnk280;
    TUINT8 m_aUnk284[0xc];
    TVector4 m_oVec290;
    TVector4 m_oVec2A0;
    TFLOAT m_fUnk2B0;
    TFLOAT m_fUnk2B4;
    TUINT8 m_aUnk2B8[0x110];
    TFLOAT m_fUnk3C8;
    TUINT8 m_aUnk3CC[4];
    TVector4 m_oVec3D0;
    TVector4 m_oVec3E0;
    TFLOAT m_fUnk3F0;
    TINT m_iUnk3F4;
};

AVisibleEntity *TUnk7F0BE9A4::Unk7F0C1A90() const { return m_pOwner; }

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

TFLOAT TUnk7F0BE9A4::Unk7F0C1214()
{
    TBOOL bUnk = TTRUE;
    if ((m_iUnk3F4 & 1) == 0)
        bUnk = TFALSE;
    if (bUnk == TTRUE)
        return m_fUnk3C8;
    return lbl_80135518->m_fUnk04;
}

void TUnk7F0BE9A4::Unk7F0C11A0(const TVector4 &a_rcDirection, TBOOL a_bNormalise, TFLOAT a_fUnk2B0, TFLOAT a_fUnk2B4)
{
    m_fUnk2B4 = a_fUnk2B4;
    m_fUnk2B0 = a_fUnk2B0;
    if (a_bNormalise != TFALSE) {
        m_oVec290 = a_rcDirection;
        m_oVec290.NormaliseXZ();
    }
    Unk7F0C1170(a_rcDirection);
}

void TUnk7F0BE9A4::Unk7F0C000C(const TVector4 &a_rcVec)
{
    TVector4 vDirection = a_rcVec - m_pOwner->m_oTransform.GetTranslation();
    m_oVec2A0 = vDirection;
    m_oVec2A0.NormaliseXZ();
    m_pOwner->Unk7F0C2838(a_rcVec);
}

void Unk7F0BEC6C() __asm__("fn_7F0BEC6C");

void Unk7F0BEC6C()
{
    delete lbl_8013551C;
    lbl_8013551C = TNULL;
    lbl_80135518 = TNULL;
}

class TUnk7F0C9FFC {
public:
    void Unk7F0C9FFC(TINT a_iId, const TVector4 &a_rcVec, const TCHAR *a_szName) __asm__("fn_7F0C9FFC");
};

class TUnk7F086D28 {
public:
    virtual TINT Unk0(const TVector4 &a_rcVec, void *a_pUnk) __asm__("Unk0__12TUnk7F07A97C");
    virtual bool Unk1(const TVector4 &a_rcVec) __asm__("Unk1__12TUnk7F07A97C");
    virtual TBOOL Unk2(const TVector4 &a_rcVec) __asm__("Unk2__12TUnk7F07A97C");
    virtual TBOOL Unk3(const TVector4 &a_rcVec) __asm__("Unk3__12TUnk7F07A97C");
    virtual TINT Unk4(TINT a_iId);
    virtual void Unk5(const TString8 &a_rName, TINT a_iUnk);
    virtual TBOOL Unk6() __asm__("Unk7F086CEC__12TUnk7F086D28");
    virtual void Unk7() __asm__("Unk7__12TUnk7F07A97C");
};

class TUnk7F0C1BE8 : public TUnk7F086D28 {
public:
    virtual TINT Unk7F0C1C5C(const TVector4 &a_rcVec, void *a_pUnk) __asm__("fn_7F0C1C5C");
    virtual bool Unk7F0C1D08(const TVector4 &a_rcVec) __asm__("fn_7F0C1D08");
    virtual TBOOL Unk7F0C1D24(const TVector4 &a_rcVec) __asm__("fn_7F0C1D24");
    virtual TBOOL Unk7F0C1D40(const TVector4 &a_rcVec) __asm__("fn_7F0C1D40");
    virtual TINT Unk7F0C1C1C(TINT a_iId) __asm__("fn_7F0C1C1C");
    virtual void Unk7F0C1D5C(const TString8 &a_rName, TINT a_iUnk) __asm__("fn_7F0C1D5C");

    TUnk7F0C9FFC *m_pUnk04;
    TCHAR m_szName[0x40];
    TINT m_iUnk48;
    TINT m_iUnk4C;
    TVector4 m_oVec50;
    TVector4 m_oVec60;
    TVector4 m_oVec70;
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

TINT TUnk7F0C1BE8::Unk7F0C1C1C(TINT a_iId)
{
    if (m_pUnk04 != TNULL)
        m_pUnk04->Unk7F0C9FFC(a_iId, TVector4::VEC_ZERO, lbl_8005720C);
    return 0;
}

void TUnk7F0C1BE8::Unk7F0C1D5C(const TString8 &a_rName, TINT a_iUnk)
{
    strcpy(m_szName, a_rName.m_pBuffer);
    m_iUnk48 = a_iUnk;
}


class TUnk7F0C1B4C : public TUnk7F086D28 {
public:
    virtual TINT Unk7F0C1B80(TINT a_iId) __asm__("fn_7F0C1B80");
    virtual void Unk7F0C1BC0(const TString8 &a_rName, TINT a_iUnk) __asm__("fn_7F0C1BC0");

    TUnk7F0C9FFC *m_pUnk04;
    TCHAR m_szName[0x40];
};

TINT TUnk7F0C1B4C::Unk7F0C1B80(TINT a_iId)
{
    if (m_pUnk04 != TNULL)
        m_pUnk04->Unk7F0C9FFC(a_iId, TVector4::VEC_ZERO, lbl_8005720C);
    return 0;
}

void TUnk7F0C1B4C::Unk7F0C1BC0(const TString8 &a_rName, TINT)
{
    strcpy(m_szName, a_rName.m_pBuffer);
}

