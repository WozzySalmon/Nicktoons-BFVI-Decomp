// Registers class AProjectileSeedPod.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AGenericProjectile.h"

class AProjectileSeedPod;

class TUnk7F15C758 {
public:
    TUnk7F15C758(AProjectileSeedPod *a_pOwner, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AProjectileSeedPod : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSeedPod(TINT a_iUnk);
    virtual ~AProjectileSeedPod();

    virtual void Unk06(void *a_pUnk) __asm__("fn_7F15AC88");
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

