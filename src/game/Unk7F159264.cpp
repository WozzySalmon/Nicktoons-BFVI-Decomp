// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectilePeeler: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectilePeeler;

class TUnk7F15C758 {
public:
    TUnk7F15C758(AProjectilePeeler *a_pOwner, float a_fValue, TINT a_iValue, TINT a_iOther)
        __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iType, TUnk7F15C758 *a_pChild) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();

    virtual void V1(void *a_pArg) __asm__("fn_7F15CD84");
    virtual void V2(float a_fValue) __asm__("fn_7F15CF50");
    virtual void V3(int a_iValue) __asm__("fn_7F15D2D4");
    virtual void V4() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void V5(void *a_pArg) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void V6() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void V7(void *a_pArg) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual int V8() __asm__("fn_7F15D5C0");

    void Init(void *a_pArg) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

    static TClass ms_oClass;
};

class AProjectilePeeler : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePeeler();

    AProjectilePeeler() __asm__("fn_7F1592D4");

    virtual void V1(void *a_pArg) __asm__("fn_7F159378");
    virtual void V2(float a_fValue) __asm__("fn_7F1593BC");
    virtual void V4() __asm__("fn_7F1593DC");
    virtual void V5(void *a_pArg) __asm__("fn_7F1593FC");
    virtual void V7(void *a_pArg) __asm__("fn_7F159430");

    void Reset() __asm__("fn_7F159398");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectilePeeler::GetClass() const { return &ms_oClass; }
TObject *AProjectilePeeler::CreateTObject() { return (TObject *)new AProjectilePeeler(); }
TObject *AProjectilePeeler::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectilePeeler(); }
void AProjectilePeeler::InitialiseClass() {}
void AProjectilePeeler::DeinitialiseClass() {}
TClass AProjectilePeeler::ms_oClass("AProjectilePeeler", &AGenericProjectile::ms_oClass, AProjectilePeeler::CreateTObject, AProjectilePeeler::CreateTObjectInPlace,
                       AProjectilePeeler::InitialiseClass, AProjectilePeeler::DeinitialiseClass, 0x10000,
                       sizeof(AProjectilePeeler), 16);

AProjectilePeeler::AProjectilePeeler()
    : AGenericProjectile(9, new TUnk7F15C758(this, 0.15f, 0x140, 0)) {}

AProjectilePeeler::~AProjectilePeeler() {}

void AProjectilePeeler::V1(void *a_pArg) { AGenericProjectile::V1(a_pArg); }

void AProjectilePeeler::V2(float a_fValue) { AGenericProjectile::V2(a_fValue); }

void AProjectilePeeler::V4() { Reset(); }

void AProjectilePeeler::V5(void *a_pArg)
{
    AGenericProjectile::Init(a_pArg);
    Reset();
}

void AProjectilePeeler::V7(void *a_pArg)
{
    AGenericProjectile::Init(a_pArg);
    Reset();
}

void AProjectilePeeler::Reset() { AGenericProjectile::V3(1); }
