// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileEctoBolt: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pUnk, TUINT a_uiUnk, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iUnk, TUnk7F15C758 *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();

    virtual void Unk7F157D9C() __asm__("fn_7F15CD84");
    virtual void Unk7F157DE0(TFLOAT a_fUnk) __asm__("fn_7F15CF50");
    virtual void Unk7F15D2D4(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk7F157E00() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F157E20(void *a_pUnk) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC3C() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F157E54(void *a_pUnk) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual TINT Unk7F15D5C0() __asm__("fn_7F15D5C0");

    void Unk7F15D494(void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

    static TClass ms_oClass;
};

class AProjectileEctoBolt : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileEctoBolt();
    virtual ~AProjectileEctoBolt();

    virtual void Unk7F157D9C();
    virtual void Unk7F157DE0(TFLOAT a_fUnk);
    virtual void Unk7F157E00();
    virtual void Unk7F157E20(void *a_pUnk);
    virtual void Unk7F157E54(void *a_pUnk);

    void Unk7F157DBC();

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileEctoBolt::GetClass() const { return &ms_oClass; }
TObject *AProjectileEctoBolt::CreateTObject() { return (TObject *)new AProjectileEctoBolt(); }
TObject *AProjectileEctoBolt::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileEctoBolt(); }
void AProjectileEctoBolt::InitialiseClass() {}
void AProjectileEctoBolt::DeinitialiseClass() {}
TClass AProjectileEctoBolt::ms_oClass("AProjectileEctoBolt", &AGenericProjectile::ms_oClass, AProjectileEctoBolt::CreateTObject, AProjectileEctoBolt::CreateTObjectInPlace,
                       AProjectileEctoBolt::InitialiseClass, AProjectileEctoBolt::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileEctoBolt), 16);

AProjectileEctoBolt::AProjectileEctoBolt()
    : AGenericProjectile(2, new TUnk7F15C758(this, 0x140, 0, 0.15f))
{
}

AProjectileEctoBolt::~AProjectileEctoBolt() {}

void AProjectileEctoBolt::Unk7F157D9C()
{
    AGenericProjectile::Unk7F157D9C();
}

void AProjectileEctoBolt::Unk7F157DBC()
{
    AGenericProjectile::Unk7F15D2D4(1);
}

void AProjectileEctoBolt::Unk7F157DE0(TFLOAT a_fUnk)
{
    AGenericProjectile::Unk7F157DE0(a_fUnk);
}

void AProjectileEctoBolt::Unk7F157E00()
{
    Unk7F157DBC();
}

void AProjectileEctoBolt::Unk7F157E20(void *a_pUnk)
{
    AGenericProjectile::Unk7F15D494(a_pUnk);
    Unk7F157DBC();
}

void AProjectileEctoBolt::Unk7F157E54(void *a_pUnk)
{
    AGenericProjectile::Unk7F15D494(a_pUnk);
    Unk7F157DBC();
}
