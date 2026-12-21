#include <new>
#include "toshi/TObject.h"
#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TUnkAFairyData {
public:
    TUINT8 m_aUnk[0x88];
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
    TFLOAT m_fUnk98;
};

class TUnkAFairyInner {
public:
    TUINT8 m_aUnk[0x14];
    TUnkAFairyData *m_pUnk14;
};

class TUnkAFairyModel {
public:
    TUINT8 m_aUnk[0x40];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x28];
    TUnkAFairyInner *m_pUnk78;
};

class AVisibleEntity : public TObject {
public:
    AVisibleEntity() __asm__("fn_7F0CBD9C");
    virtual ~AVisibleEntity();

    virtual void Unk7F0FD10C(TFLOAT a_f) __asm__("fn_7F0FD10C");
    virtual void Unk7F0CC204() __asm__("fn_7F0CC204");
    virtual void Unk7F0FCCC8();
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bFlag) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const TVector4 &a_rcVec) __asm__("fn_7F0C289C");
    virtual void *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C2974() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C2284() __asm__("fn_7F0C2284");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0FD08C(TINT a_iEvent) __asm__("fn_7F0FD08C");
    virtual void Unk7F0FCDB8(TINT a_iEvent) __asm__("fn_7F0FCDB8");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void UnkPure38() = 0;

    static TClass ms_oClass;

    TUINT8 m_aUnk4[0xC];
    TMatrix44 m_oTransform;
    TUINT8 m_aUnk50[0x20];
    TBitField<32> *m_pUnk70;
    TUINT8 m_aUnk74[0x1C];
    TUINT8 m_aUnk90[0x90];
};

class AFairy : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    AFairy(TFLOAT a_f) __asm__("fn_7F0FCBC0");
    virtual ~AFairy();

    virtual void Unk7F0FCCC8();
    virtual void UnkPure39() = 0;

    TUnkAFairyData *Unk7F0FCDA8();

    TUnkAFairyModel *m_pUnk120;
    TFLOAT m_fUnk124;
    TUINT8 m_aUnk128[8];
    TVector4 m_vUnk130;
    TVector4 m_vUnk140;
    TVector4 m_vUnk150;
};

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern TVector4 lbl_800CFE40 __asm__("lbl_800CFE40");
extern void *lbl_8013558C;

void fn_7F0CBEE0(AVisibleEntity *a_pThis) __asm__("fn_7F0CBEE0");
void *fn_7F10E378(void *a_pArg, TINT a_iArg) __asm__("fn_7F10E378");
void fn_7F161F18(void *a_pArg, const TMatrix44 &a_rcMat) __asm__("fn_7F161F18");
void fn_7F0C2090(AVisibleEntity *a_pThis, TINT a_iArg) __asm__("fn_7F0C2090");

TDEFINE_CLASS_NORUNTIME(AFairy, AVisibleEntity, 0x10000, 1);

AFairy::AFairy(TFLOAT a_f)
    : m_fUnk124(a_f)
{
    m_vUnk130 = lbl_800CFFF0;
    m_vUnk140 = lbl_800CFFF0;
    m_vUnk150 = lbl_800CFE40;
    m_pUnk70->m_Values[0] |= 0x100;
}

AFairy::~AFairy() {}

void AFairy::Unk7F0FCCC8()
{
    fn_7F0CBEE0(this);
    m_pUnk120 = (TUnkAFairyModel *)fn_7F10E378(lbl_8013558C, 5);
    TVector4 v = m_pUnk120->m_vUnk40;
    v.y -= Unk7F0FCDA8()->m_fUnk88;
    v.x += Unk7F0FCDA8()->m_fUnk90;
    Unk7F0C2838(v);
    fn_7F161F18(Unk7F0CC3F0(), m_oTransform);
    fn_7F0C2090(this, 0);
}

TUnkAFairyData *AFairy::Unk7F0FCDA8()
{
    return m_pUnk120->m_pUnk78->m_pUnk14;
}

