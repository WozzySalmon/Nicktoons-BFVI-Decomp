// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVortexOozeBall: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

extern const TVector4 lbl_800CFFF0 __asm__("lbl_800CFFF0");

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pOwner, TFLOAT a_fValue, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F15C758");

    TUINT8 m_aUnk00[0x10];
    TFLOAT m_fUnk10;
};

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    virtual void Unk7F15CD84() __asm__("fn_7F15CD84");
    virtual void Unk7F15CF50() __asm__("fn_7F15CF50");
    virtual void Unk7F15D2D4() __asm__("fn_7F15D2D4");
    virtual void Unk7F15DC34() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC38() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC3C() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC40() __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15D5C0() __asm__("fn_7F15D5C0");
    AGenericProjectile(TINT a_iType, TUnk7F15C758 *a_pHelper) __asm__("fn_7F15CB5C");
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x4c];
    TUnk7F15C758 *m_pUnk50;
    TUINT8 m_aUnk54[0x28c];
};

class AProjectileVortexOozeBall : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVortexOozeBall();
    virtual void Unk7F15DC34() __asm__("fn_7F15BCB8");
    virtual void Unk7F15DC3C() __asm__("fn_7F15BE88");
    AProjectileVortexOozeBall() __asm__("fn_7F15BBDC");
    void Unk7F15BCAC(TFLOAT a_fValue);

    TVector4 m_vUnk2E0;
};

TClass *AProjectileVortexOozeBall::GetClass() const { return &ms_oClass; }
TObject *AProjectileVortexOozeBall::CreateTObject() { return (TObject *)new AProjectileVortexOozeBall(); }
TObject *AProjectileVortexOozeBall::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileVortexOozeBall(); }
void AProjectileVortexOozeBall::InitialiseClass() {}
void AProjectileVortexOozeBall::DeinitialiseClass() {}
TClass AProjectileVortexOozeBall::ms_oClass("AProjectileVortexOozeBall", &AGenericProjectile::ms_oClass, AProjectileVortexOozeBall::CreateTObject, AProjectileVortexOozeBall::CreateTObjectInPlace,
                       AProjectileVortexOozeBall::InitialiseClass, AProjectileVortexOozeBall::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVortexOozeBall), 16);

AProjectileVortexOozeBall::AProjectileVortexOozeBall()
    : AGenericProjectile(0x15, new TUnk7F15C758(this, 0.5f, -0x93, 0)),
      m_vUnk2E0(lbl_800CFFF0)
{
}

AProjectileVortexOozeBall::~AProjectileVortexOozeBall() {}

void AProjectileVortexOozeBall::Unk7F15BCAC(TFLOAT a_fValue)
{
    m_pUnk50->m_fUnk10 = a_fValue;
}
