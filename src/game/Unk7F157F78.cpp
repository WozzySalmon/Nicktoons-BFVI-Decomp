// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileGenOoze: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");

void fn_7F137BBC(void *a_pUnk, const TVector4 &a_rVec) __asm__("fn_7F137BBC");

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pUnk, TFLOAT a_fUnk, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();
    static TClass ms_oClass;

    virtual void Unk7F15CD84(void *a_pUnk) __asm__("fn_7F15CD84");
    virtual void Unk7F15CF50(void *a_pUnk) __asm__("fn_7F15CF50");
    virtual void Unk7F15D2D4(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk7F1580B8() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC38() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC3C() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC40() __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15D5C0() __asm__("fn_7F15D5C0");
};

class TUnk7F15CD84 {
public:
    TUINT8 m_aUnk[0x178];
    void *m_pUnk178;
};

class AProjectileGenOoze : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileGenOoze();

    AProjectileGenOoze();
    virtual void Unk7F1580B8();

    TUINT8 m_aUnk04[4];
    TUnk7F15CD84 *m_pUnk08;
    TUINT8 m_aUnk0C[0x2d4];
    TVector4 m_oUnk2E0;
};

TClass *AProjectileGenOoze::GetClass() const { return &ms_oClass; }
TObject *AProjectileGenOoze::CreateTObject() { return (TObject *)new AProjectileGenOoze(); }
TObject *AProjectileGenOoze::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileGenOoze(); }
void AProjectileGenOoze::InitialiseClass() {}
void AProjectileGenOoze::DeinitialiseClass() {}
TClass AProjectileGenOoze::ms_oClass("AProjectileGenOoze", &AGenericProjectile::ms_oClass, AProjectileGenOoze::CreateTObject, AProjectileGenOoze::CreateTObjectInPlace,
                       AProjectileGenOoze::InitialiseClass, AProjectileGenOoze::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGenOoze), 16);

AProjectileGenOoze::AProjectileGenOoze()
    : AGenericProjectile(0x10, new TUnk7F15C758(this, 0.279f, -0xb1, 0))
{
    m_oUnk2E0 = lbl_800CFFF0;
}

AProjectileGenOoze::~AProjectileGenOoze() {}

void AProjectileGenOoze::Unk7F1580B8()
{
    TVector4 vUnk = m_oUnk2E0;
    fn_7F137BBC(m_pUnk08->m_pUnk178, vUnk);
    Unk7F15D2D4(1);
}
