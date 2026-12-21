#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class AModelInstance;
class TModelManager;
class TModelAnimInterface;

void fn_7F02885C(void *a_pUnk, TFLOAT a_fUnk) __asm__("fn_7F02885C");
void fn_7F15B7CC(void *a_pThis) __asm__("fn_7F15B7CC");
void fn_7F15D494(void *a_pThis, void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk) __asm__("fn_7F15C758");
    TUINT8 m_aUnk[0x14];
};

class AModelInstance {
public:
    void Unk7F0267A0(TFLOAT a_fDeltaTime) __asm__("fn_7F0267A0");
    void Unk7F02685C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02685C");
    TUINT8 m_aUnk00[0x48];
    TModelAnimInterface *m_pUnk48;
    void *m_pUnk4C;
    TUINT8 m_aUnk50[0xC];
    TUINT16 m_uiUnk5C;
};

class TModelManager {
public:
    AModelInstance *CreateModelInstance(const TCHAR *a_szName, TINT a_iFlags) __asm__("fn_7F025B30");
    void DestroyModelInstance(AModelInstance *a_pModel) __asm__("fn_7F025DB0");
};

extern TModelManager *lbl_80135124;

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iUnk, TUnk7F15C758 *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();
    virtual void Unk03(void *a_pUnk) __asm__("fn_7F15CD84");
    virtual void Unk04(TFLOAT a_fDeltaTime) __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk06() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk07(void *a_pUnk) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk08(void *a_pUnk) __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk09(void *a_pUnk) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual TINT Unk10() __asm__("fn_7F15D5C0");

    void Unk7F15D494(void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

    static TClass ms_oClass;

    TUINT8 m_bUnk04;
    TUINT8 m_aUnk05[3];
    void *m_pUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TUINT8 m_aUnk14[0xC];
    TVector4 m_vUnk20;
    TVector4 m_vUnk30;
    TVector4 m_vUnk40;
    void *m_pUnk50;
    TUINT8 m_aUnk54[0x28c];
};

class AProjectileTurretMissile : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileTurretMissile(TINT a_iUnk, const TCHAR *a_szName, TFLOAT a_fUnk) __asm__("fn_7F15B530");
    virtual ~AProjectileTurretMissile();
    virtual void Unk03(void *a_pUnk) __asm__("fn_7F15B648");
    virtual void Unk04(TFLOAT a_fDeltaTime);
    virtual void Unk06();
    virtual void Unk07(void *a_pUnk);
    virtual void Unk08(void *a_pUnk);
    virtual void Unk09(void *a_pUnk);
    virtual TINT Unk10();
    virtual void Unk11();


    AModelInstance *m_pUnk2E0;
    TINT m_iUnk2E4;
    TFLOAT m_fUnk2E8;
    TUINT8 m_aUnk2EC[4];
};

TClass *AProjectileTurretMissile::GetClass() const { return &ms_oClass; }

void AProjectileTurretMissile::InitialiseClass() {}
void AProjectileTurretMissile::DeinitialiseClass() {}

TClass AProjectileTurretMissile::ms_oClass("AProjectileTurretMissile", &AGenericProjectile::ms_oClass, AProjectileTurretMissile::CreateTObject, AProjectileTurretMissile::CreateTObjectInPlace,
                       AProjectileTurretMissile::InitialiseClass, AProjectileTurretMissile::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretMissile), 16);

TObject *AProjectileTurretMissile::CreateTObject()
{
    return new AProjectileTurretMissile(0xD, "fishfood.trb", 0.15f);
}

TObject *AProjectileTurretMissile::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) AProjectileTurretMissile(0xD, "fishfood.trb", 0.15f);
}

AProjectileTurretMissile::AProjectileTurretMissile(TINT a_iUnk, const TCHAR *a_szName, TFLOAT a_fUnk)
    : AGenericProjectile(a_iUnk, new TUnk7F15C758(this, -0x93, 0, a_fUnk)),
      m_pUnk2E0(TNULL),
      m_iUnk2E4(-1)
{
    if (a_szName != TNULL)
    {
        m_pUnk2E0 = lbl_80135124->CreateModelInstance(a_szName, 1);
        m_pUnk2E0->m_uiUnk5C &= ~1;
    }
}

AProjectileTurretMissile::~AProjectileTurretMissile()
{
    if (m_pUnk2E0 != TNULL)
        lbl_80135124->DestroyModelInstance(m_pUnk2E0);
}

void AProjectileTurretMissile::Unk11()
{
    if (m_pUnk2E0 != TNULL)
    {
        if (m_iUnk2E4 != -1)
            fn_7F02885C(m_pUnk2E0->m_pUnk48, 0.0f);
        m_pUnk2E0->m_uiUnk5C &= ~1;
    }
    AGenericProjectile::Unk05(1);
}

void AProjectileTurretMissile::Unk04(TFLOAT a_fDeltaTime)
{
    m_fUnk2E8 -= a_fDeltaTime;
    if (!(m_fUnk2E8 >= 0.0f))
        Unk11();
    else
    {
        AGenericProjectile::Unk04(a_fDeltaTime);
        fn_7F15B7CC(this);
    }
}

void AProjectileTurretMissile::Unk06()
{
    Unk11();
}

void AProjectileTurretMissile::Unk07(void *a_pUnk)
{
    Unk7F15D494(a_pUnk);
    Unk11();
}

void AProjectileTurretMissile::Unk08(void *a_pUnk)
{
    Unk7F15D494(a_pUnk);
    Unk11();
}

void AProjectileTurretMissile::Unk09(void *a_pUnk)
{
    Unk7F15D494(a_pUnk);
    Unk11();
}

TINT AProjectileTurretMissile::Unk10()
{
    return 6;
}
