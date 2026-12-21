// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileWandaStar: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileWandaStar;

class TUnk7F15C758 {
public:
    TUnk7F15C758(AProjectileWandaStar *a_pOwner, TFLOAT a_fUnk, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iUnk, TUnk7F15C758 *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();

    virtual void Unk03(TINT a_iUnk) __asm__("fn_7F15CD84");
    virtual void Unk04(TFLOAT a_fUnk) __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iFlag) __asm__("fn_7F15D2D4");
    virtual void Unk06() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk07(void *a_pUnk) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk08() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk09(void *a_pUnk) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk0A() __asm__("fn_7F15D5C0");

    void Unk7F15D494(void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

    static TClass ms_oClass;
};

class AProjectileWandaStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWandaStar();
    virtual ~AProjectileWandaStar();

    virtual void Unk03(TINT a_iUnk);
    virtual void Unk04(TFLOAT a_fUnk);
    virtual void Unk06();
    virtual void Unk07(void *a_pUnk);
    virtual void Unk09(void *a_pUnk);

    void Unk7F15C248();

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileWandaStar::GetClass() const { return &ms_oClass; }
TObject *AProjectileWandaStar::CreateTObject() { return (TObject *)new AProjectileWandaStar(); }
TObject *AProjectileWandaStar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileWandaStar(); }
void AProjectileWandaStar::InitialiseClass() {}
void AProjectileWandaStar::DeinitialiseClass() {}
TClass AProjectileWandaStar::ms_oClass("AProjectileWandaStar", &AGenericProjectile::ms_oClass, AProjectileWandaStar::CreateTObject, AProjectileWandaStar::CreateTObjectInPlace,
                       AProjectileWandaStar::InitialiseClass, AProjectileWandaStar::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileWandaStar), 16);

AProjectileWandaStar::~AProjectileWandaStar() {}

AProjectileWandaStar::AProjectileWandaStar()
    : AGenericProjectile(8, new TUnk7F15C758(this, 0.1f, 0x140, 0))
{
}

void AProjectileWandaStar::Unk03(TINT a_iUnk)
{
    AGenericProjectile::Unk03(a_iUnk);
}

void AProjectileWandaStar::Unk04(TFLOAT a_fUnk)
{
    AGenericProjectile::Unk04(a_fUnk);
}

void AProjectileWandaStar::Unk7F15C248()
{
    AGenericProjectile::Unk05(1);
}

void AProjectileWandaStar::Unk06()
{
    Unk7F15C248();
}

void AProjectileWandaStar::Unk07(void *a_pUnk)
{
    AGenericProjectile::Unk7F15D494(a_pUnk);
    Unk7F15C248();
}

void AProjectileWandaStar::Unk09(void *a_pUnk)
{
    AGenericProjectile::Unk7F15D494(a_pUnk);
    Unk7F15C248();
}
