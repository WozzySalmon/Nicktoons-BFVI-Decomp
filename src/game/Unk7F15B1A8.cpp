// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileThrowingStar: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileThrowingStar;

class TUnk7F15C758 {
public:
    TUnk7F15C758(AProjectileThrowingStar *a_pOwner, TFLOAT a_fUnk, TINT a_iUnk, TINT a_iUnk2)
        __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iType, void *a_pObject) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();

    virtual void Unk03(void *a_pArg) __asm__("fn_7F15CD84");
    virtual void Unk04(TFLOAT a_fDeltaTime) __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iFlag) __asm__("fn_7F15D2D4");
    virtual void Unk06(void *a_pArg) __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk07(void *a_pArg) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk08() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk09(void *a_pArg) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual TINT Unk0A() __asm__("fn_7F15D5C0");

    static TClass ms_oClass;
};

class AProjectileThrowingStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileThrowingStar();
    virtual ~AProjectileThrowingStar();

    virtual void Unk03(void *a_pArg);
    virtual void Unk04(TFLOAT a_fDeltaTime);
    virtual void Unk06(void *a_pArg);
    virtual void Unk07(void *a_pArg);
    virtual void Unk09(void *a_pArg);

    void Unk7F15B2DC();

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileThrowingStar::GetClass() const { return &ms_oClass; }
TObject *AProjectileThrowingStar::CreateTObject() { return (TObject *)new AProjectileThrowingStar(); }
TObject *AProjectileThrowingStar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileThrowingStar(); }
void AProjectileThrowingStar::InitialiseClass() {}
void AProjectileThrowingStar::DeinitialiseClass() {}
TClass AProjectileThrowingStar::ms_oClass("AProjectileThrowingStar", &AGenericProjectile::ms_oClass, AProjectileThrowingStar::CreateTObject, AProjectileThrowingStar::CreateTObjectInPlace,
                       AProjectileThrowingStar::InitialiseClass, AProjectileThrowingStar::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileThrowingStar), 16);

AProjectileThrowingStar::~AProjectileThrowingStar() {}

void fn_7F15D494(void *a_pThis, void *a_pArg) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

AProjectileThrowingStar::AProjectileThrowingStar()
    : AGenericProjectile(0xa, new TUnk7F15C758(this, 0.1f, 0x140, 0))
{
}

void AProjectileThrowingStar::Unk03(void *a_pArg)
{
    AGenericProjectile::Unk03(a_pArg);
}

void AProjectileThrowingStar::Unk04(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Unk04(a_fDeltaTime);
}

void AProjectileThrowingStar::Unk7F15B2DC()
{
    AGenericProjectile::Unk05(1);
}

void AProjectileThrowingStar::Unk06(void *a_pArg)
{
    Unk7F15B2DC();
}

void AProjectileThrowingStar::Unk07(void *a_pArg)
{
    fn_7F15D494(this, a_pArg);
    Unk7F15B2DC();
}

void AProjectileThrowingStar::Unk09(void *a_pArg)
{
    fn_7F15D494(this, a_pArg);
    Unk7F15B2DC();
}
