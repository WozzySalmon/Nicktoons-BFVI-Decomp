#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

extern TVector4 lbl_800CFFF0;

struct TAnimChannel {
    char m_szName[16];
    TFLOAT m_fUnk10;
};

extern TAnimChannel lbl_80068914;

class TAnimation {
public:
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02685C");
    TINT GetNode(const TAnimChannel *a_pChannel) __asm__("fn_7F0269B4");
    void GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix) __asm__("fn_7F026A38");
};

class TModelInstance {
public:
    TUINT8 m_aUnk0[0xc];
    TAnimation *m_pAnimation;
};

TBOOL fn_7F172428(const TVector4 &a_rLeft, const TVector4 &a_rRight) __asm__("fn_7F172428");

class AVisibleEntity : public TObject {
public:
    AVisibleEntity() __asm__("fn_7F0CBD9C");
    virtual ~AVisibleEntity();
    static TClass ms_oClass;

    virtual void Unk7F0CC0A4() __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204() __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C27F4() __asm__("fn_7F0C27F4");
    virtual void Unk7F0C2130() __asm__("fn_7F0C2130");
    virtual void Unk7F0C27F8() __asm__("fn_7F0C27F8");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0() __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838() __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("fn_7F0C2928");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938() __asm__("fn_7F0C2938");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("fn_7F0C296C");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C2974() __asm__("fn_7F0C2974");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("fn_7F0C2988");
    virtual void Unk7F0C2284() __asm__("fn_7F0C2284");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("fn_7F0C2990");
    virtual void Unk7F0C2998() __asm__("fn_7F0C2998");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("fn_7F0C29AC");
    virtual void Unk7F0C29B4() __asm__("fn_7F0C29B4");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("fn_7F0C29BC");
    virtual void Unk7F0C29C0() __asm__("fn_7F0C29C0");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void *Unk7F12C670() { return TNULL; }

    void Unk7F0CBFA4() __asm__("fn_7F0CBFA4");

    TUINT8 m_aUnk4[0xc];
    TMatrix44 m_oMatrix;
    TUINT8 m_aUnk50[0xd0];
};

class APropTurretBase : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    APropTurretBase() {}
    APropTurretBase(void *a_pNode) __asm__("fn_7F12C444");
    virtual ~APropTurretBase() {}
    TVector4 &Unk7F12C4C4() __asm__("fn_7F12C4C4");
    virtual void *Unk7F12C670() __asm__("fn_7F12C670");

    void *m_pUnk120;
    TUINT8 m_aUnk124[0xc];
    TVector4 m_vUnk130;
};

TClass *APropTurretBase::GetClass() const { return &ms_oClass; }
TObject *APropTurretBase::CreateTObject() { return (TObject *)new APropTurretBase(); }
TObject *APropTurretBase::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTurretBase(); }
void APropTurretBase::InitialiseClass() {}
void APropTurretBase::DeinitialiseClass() {}

APropTurretBase::APropTurretBase(void *a_pNode)
{
    m_pUnk120 = TNULL;
    m_vUnk130 = lbl_800CFFF0;
    m_pUnk120 = a_pNode;
    Unk7F0CBFA4();
}

struct CondTempT { TFLOAT f[4]; CondTempT() {} CondTempT(const CondTempT &o) { *this = o; } };
static inline TBOOL CondTempW(const CondTempT &) { return TTRUE; }
TVector4 &APropTurretBase::Unk7F12C4C4()
{
    if ((fn_7F172428(m_vUnk130, lbl_800CFFF0)) && CondTempW(CondTempT())) {
        Unk7F0CC3F0()->m_pAnimation->SetMatrix(m_oMatrix);
        TINT iNode = Unk7F0CC3F0()->m_pAnimation->GetNode(&lbl_80068914);
        TMatrix44 oMatrix;
        Unk7F0CC3F0()->m_pAnimation->GetBoneMatrix(iNode, &oMatrix);
#if VARIANT == 0
        m_vUnk130 = oMatrix.GetTranslation();
#elif VARIANT == 1
        TVector4 oTranslation = oMatrix.GetTranslation();
        m_vUnk130 = oTranslation;
#elif VARIANT == 2
        TVector4 oTranslation;
        oTranslation = oMatrix.GetTranslation();
        m_vUnk130 = oTranslation;
#elif VARIANT == 3
        TVector4 oTranslation;
        oMatrix.GetTranslation(oTranslation);
        m_vUnk130 = oTranslation;
#endif
    }
    return m_vUnk130;
}

TClass APropTurretBase::ms_oClass("APropTurretBase", &AVisibleEntity::ms_oClass, APropTurretBase::CreateTObject,
                                  APropTurretBase::CreateTObjectInPlace, APropTurretBase::InitialiseClass,
                                  APropTurretBase::DeinitialiseClass, 0x10000, sizeof(APropTurretBase), 16);

void *APropTurretBase::Unk7F12C670()
{
    return m_pUnk120;
}
