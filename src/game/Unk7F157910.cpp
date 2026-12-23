// Registers class AProjectileDebris.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AProjectileDebris.h"

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

TClass *AProjectileDebris::GetClass() const { return &ms_oClass; }
TObject *AProjectileDebris::CreateTObject() { return (TObject *)new AProjectileDebris(); }
TObject *AProjectileDebris::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileDebris(); }
void AProjectileDebris::InitialiseClass() {}
void AProjectileDebris::DeinitialiseClass() {}
TClass AProjectileDebris::ms_oClass("AProjectileDebris", &AGenericProjectile::ms_oClass, AProjectileDebris::CreateTObject, AProjectileDebris::CreateTObjectInPlace,
                       AProjectileDebris::InitialiseClass, AProjectileDebris::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileDebris), 16);

AProjectileDebris::AProjectileDebris()
    : AGenericProjectile(7, new TUnk7F15C758(this, -0xB1, 1, 0.3f))
{
    m_iUnk2E0 = 0;
    m_fUnk2E4 = 0.0f;
    m_fUnk2E8 = 0.0f;
    m_fUnk2EC = 0.0f;
    m_fUnk2F0 = 1.0f;
}

AProjectileDebris::~AProjectileDebris() {}

void AProjectileDebris::Unk03(void *a_pUnk)
{
    AGenericProjectile::Unk03(a_pUnk);
    m_iUnk2E0 = 0;
    m_fUnk2E4 = 0.0f;
    m_fUnk2E8 = 0.0f;
    m_fUnk2EC = 0.0f;
    m_fUnk2F0 = 1.0f;
}

void AProjectileDebris::Unk7F157AA0(TINT a_iUnk)
{
}

void AProjectileDebris::Unk7F157AA4()
{
    Unk7F157AA0(0);
    AGenericProjectile::Unk05(1);
}

void AProjectileDebris::Unk04(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Unk04(a_fDeltaTime);
}

void AProjectileDebris::Unk06(void *a_pUnk)
{
    if (m_iUnk2E0 <= 1) {
        TVector4 vDirection = m_vUnk30;
        vDirection.y *= -0.25f;
        m_vUnk30 = vDirection;
        m_iUnk2E0++;
    } else {
        Unk7F157AA4();
    }
}
