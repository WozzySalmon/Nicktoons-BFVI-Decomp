// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileRipZipper: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileRipZipper;

class TUnk7F15C758 {
public:
    TUnk7F15C758(AProjectileRipZipper *a_pOwner, TFLOAT a_fUnk, TINT a_iUnk, TINT a_iUnk2) __asm__("fn_7F15C758");

    TUINT8 m_aUnk0[0x10];
    TFLOAT m_fUnk10;
};

class TUnk7F159554Arg {
public:
    TObject *m_pUnk0;
};

class APropCatapult : public TObject {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk4[0x29c];
    TObject *m_pUnk2A0;
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iUnk, TUnk7F15C758 *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();

    virtual void Unk7F15CD84(TObject *a_pUnk) __asm__("fn_7F15CD84");
    virtual void Unk7F15CF50(TFLOAT a_fUnk) __asm__("fn_7F15CF50");
    virtual void Unk7F15D2D4(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk7F15DC34() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC38(TUnk7F159554Arg *a_pArg) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC3C(TUnk7F159554Arg *a_pArg) __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC40(TUnk7F159554Arg *a_pArg) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual TINT Unk7F15D5C0() __asm__("fn_7F15D5C0");

    void Unk7F15D494(TUnk7F159554Arg *a_pArg) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

    TObject *GetUnk8() const { return m_pUnk8; }

    static TClass ms_oClass;

    TUINT8 m_aUnk4[4];
    TObject *m_pUnk8;
    TUINT8 m_aUnk0C[0x44];
    TUnk7F15C758 *m_pUnk50;
    TINT m_iUnk54;
    TINT m_iUnk58;
    TINT m_iUnk5c;
    TUINT8 m_aUnk60[4];
    TUINT32 m_iUnk64;
    TUINT8 m_aUnk68[0x278];
};

class AProjectileRipZipper : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileRipZipper();
    virtual ~AProjectileRipZipper();

    virtual void Unk7F15CF50(TFLOAT a_fUnk);
    virtual void Unk7F15DC34();
    virtual void Unk7F15DC38(TUnk7F159554Arg *a_pArg);
    virtual void Unk7F15DC3C(TUnk7F159554Arg *a_pArg);
    virtual void Unk7F15DC40(TUnk7F159554Arg *a_pArg);

    void Unk7F159668(TObject *a_pOwner, TFLOAT a_fUnk);
};

TClass *AProjectileRipZipper::GetClass() const { return &ms_oClass; }
TObject *AProjectileRipZipper::CreateTObject() { return (TObject *)new AProjectileRipZipper(); }
TObject *AProjectileRipZipper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileRipZipper(); }
void AProjectileRipZipper::InitialiseClass() {}
void AProjectileRipZipper::DeinitialiseClass() {}
TClass AProjectileRipZipper::ms_oClass("AProjectileRipZipper", &AGenericProjectile::ms_oClass, AProjectileRipZipper::CreateTObject, AProjectileRipZipper::CreateTObjectInPlace,
                       AProjectileRipZipper::InitialiseClass, AProjectileRipZipper::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileRipZipper), 16);

AProjectileRipZipper::AProjectileRipZipper()
    : AGenericProjectile(0x17, new TUnk7F15C758(this, 0.0f, -0x93, 0))
{
}

AProjectileRipZipper::~AProjectileRipZipper() {}

void AProjectileRipZipper::Unk7F159668(TObject *a_pOwner, TFLOAT a_fUnk)
{
    m_iUnk54 = 0;
    m_iUnk58 = 4;
    m_iUnk5c = 5;
    m_iUnk64 |= 0xe;
    AGenericProjectile::Unk7F15CD84(a_pOwner);
    m_pUnk50->m_fUnk10 = a_fUnk;
}

void AProjectileRipZipper::Unk7F15CF50(TFLOAT a_fUnk)
{
    AGenericProjectile::Unk7F15CF50(a_fUnk);
}

void AProjectileRipZipper::Unk7F15DC34()
{
    Unk7F15D2D4(1);
}

void AProjectileRipZipper::Unk7F15DC38(TUnk7F159554Arg *a_pArg)
{
    AGenericProjectile::Unk7F15D494(a_pArg);
    Unk7F15D2D4(1);
}

void AProjectileRipZipper::Unk7F15DC3C(TUnk7F159554Arg *a_pArg)
{
    APropCatapult *pCatapult = (APropCatapult *)m_pUnk8;
    if (pCatapult->IsA(&APropCatapult::ms_oClass) &&
        a_pArg->m_pUnk0 == pCatapult->m_pUnk2A0)
        return;

    m_iUnk58 = 0;
    AGenericProjectile::Unk7F15D494(a_pArg);
    Unk7F15D2D4(1);
}

void AProjectileRipZipper::Unk7F15DC40(TUnk7F159554Arg *a_pArg)
{
    if (a_pArg->m_pUnk0 != GetUnk8())
    {
        AGenericProjectile::Unk7F15D494(a_pArg);
        Unk7F15D2D4(1);
    }
}
