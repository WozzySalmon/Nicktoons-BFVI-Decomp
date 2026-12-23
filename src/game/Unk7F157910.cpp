// Registers class AProjectileDebris.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AGenericProjectile.h"

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk) __asm__("fn_7F15C758");

    TUINT8 m_aUnk[0x14];
};

class AProjectileDebris : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDebris();

    AProjectileDebris() __asm__("fn_7F157980");

    virtual void Unk03(void *a_pUnk) __asm__("fn_7F157A4C");
    virtual void Unk04(TFLOAT a_fDeltaTime) __asm__("fn_7F157AE0");
    virtual void Unk06(void *a_pUnk) __asm__("fn_7F157B00");

    void Unk7F157AA0(TINT a_iUnk) __asm__("fn_7F157AA0");
    void Unk7F157AA4() __asm__("fn_7F157AA4");

    TINT m_iUnk2E0;
    TFLOAT m_fUnk2E4;
    TFLOAT m_fUnk2E8;
    TFLOAT m_fUnk2EC;
    TFLOAT m_fUnk2F0;
    TUINT8 m_aUnk2F4[0xC];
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
