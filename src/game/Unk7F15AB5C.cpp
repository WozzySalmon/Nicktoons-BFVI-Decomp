// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileSeedPod: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class AProjectileSeedPod;

class TUnk7F15C758 {
public:
    TUnk7F15C758(AProjectileSeedPod *a_pOwner, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AGenericProjectile : public TObject {
public:
    AGenericProjectile(TINT a_iUnk, TUnk7F15C758 *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();

    virtual void Unk03(TFLOAT a_fDeltaTime) __asm__("fn_7F15CD84");
    virtual void Unk04() __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk06() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk07() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk08(void *a_pUnk) __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk09() __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk10() __asm__("fn_7F15D5C0");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[4];  // 0x04
    void *m_pUnk08;      // 0x08
    TUINT8 m_aUnk0C[0x14]; // 0x0C
    TVector4 m_vUnk20;   // 0x20
    TUINT8 m_aUnk30[0x28]; // 0x30
    TUINT m_uiUnk58;     // 0x58
    TUINT m_uiUnk5C;     // 0x5C
    TUINT8 m_aUnk60[0x280]; // 0x60
};

class AProjectileSeedPod : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSeedPod(TINT a_iUnk);
    virtual ~AProjectileSeedPod();

    virtual void Unk06() __asm__("fn_7F15AC88");
    virtual void Unk08(void *a_pUnk) __asm__("fn_7F15AF70");

    TFLOAT m_fUnk2E0;      // 0x2E0
    TUINT8 m_aUnk2E4[0xC]; // 0x2E4
};

TClass *AProjectileSeedPod::GetClass() const { return &ms_oClass; }
TObject *AProjectileSeedPod::CreateTObject() { return new AProjectileSeedPod(0xB); }
TObject *AProjectileSeedPod::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileSeedPod(0xB); }
void AProjectileSeedPod::InitialiseClass() {}
void AProjectileSeedPod::DeinitialiseClass() {}
TClass AProjectileSeedPod::ms_oClass("AProjectileSeedPod", &AGenericProjectile::ms_oClass, AProjectileSeedPod::CreateTObject, AProjectileSeedPod::CreateTObjectInPlace,
                       AProjectileSeedPod::InitialiseClass, AProjectileSeedPod::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileSeedPod), 16);

AProjectileSeedPod::AProjectileSeedPod(TINT a_iUnk)
    : AGenericProjectile(a_iUnk, new TUnk7F15C758(this, -0x93, 0, 0.279f))
{
    m_fUnk2E0 = 0.0f;
}

AProjectileSeedPod::~AProjectileSeedPod() {}

