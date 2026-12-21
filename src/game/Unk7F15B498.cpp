#include <new>
#include "toshi/TObject.h"

extern void *lbl_80135124;
void fn_7F025DB0(void *a_pManager, void *a_pTarget) __asm__("fn_7F025DB0");
void fn_7F02885C(void *a_pUnk, TFLOAT a_fUnk) __asm__("fn_7F02885C");
void fn_7F15B7CC(void *a_pThis) __asm__("fn_7F15B7CC");
void fn_7F15D494(void *a_pThis, void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

struct TUnk7F15B498Target {
    TUINT8 m_aUnk00[0x48];
    void *m_pUnk48;
    TUINT8 m_aUnk4C[0x10];
    TUINT16 m_uiUnk5C;
};

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    virtual void Unk03(void *a_pUnk) __asm__("fn_7F15CD84");
    virtual void Unk04(TFLOAT a_fDeltaTime) __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk06() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk07(void *a_pUnk) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk08(void *a_pUnk) __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk09(void *a_pUnk) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual TINT Unk10() __asm__("fn_7F15D5C0");

    static TClass ms_oClass;

    TUINT8 m_aUnk[0x2dc];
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

    TUnk7F15B498Target *m_pUnk2E0;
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

AProjectileTurretMissile::~AProjectileTurretMissile()
{
    if (m_pUnk2E0 != TNULL)
        fn_7F025DB0(lbl_80135124, m_pUnk2E0);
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
    fn_7F15D494(this, a_pUnk);
    Unk11();
}

void AProjectileTurretMissile::Unk08(void *a_pUnk)
{
    fn_7F15D494(this, a_pUnk);
    Unk11();
}

void AProjectileTurretMissile::Unk09(void *a_pUnk)
{
    fn_7F15D494(this, a_pUnk);
    Unk11();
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

TINT AProjectileTurretMissile::Unk10()
{
    return 6;
}
