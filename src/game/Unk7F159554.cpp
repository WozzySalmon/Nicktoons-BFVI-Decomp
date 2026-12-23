// Registers class AProjectileRipZipper.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AProjectileRipZipper.h"
#include "game/APropCatapult.h"
#include "game/TUnk7F15C758.h"

// What a projectile hit.
struct TUnk7F159554Hit {
    TObject *m_pObject;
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
    m_iUnk5C = 5;
    m_uiUnk64 |= 0xe;
    AGenericProjectile::Unk03(a_pOwner);
    ((TUnk7F15C758 *)m_pUnk50)->m_fUnk10 = a_fUnk;
}

void AProjectileRipZipper::Unk04(TFLOAT a_fUnk)
{
    AGenericProjectile::Unk04(a_fUnk);
}

void AProjectileRipZipper::Unk06(void *a_pUnk)
{
    Unk05(1);
}

void AProjectileRipZipper::Unk07(void *a_pHit)
{
    AGenericProjectile::Unk7F15D494(a_pHit);
    Unk05(1);
}

void AProjectileRipZipper::Unk08(void *a_pHit)
{
    APropCatapult *pCatapult = (APropCatapult *)m_pUnk08;
    if (pCatapult->IsA(&APropCatapult::ms_oClass) &&
        ((TUnk7F159554Hit *)a_pHit)->m_pObject == pCatapult->m_pUnk2A0)
        return;

    m_iUnk58 = 0;
    AGenericProjectile::Unk7F15D494(a_pHit);
    Unk05(1);
}

void AProjectileRipZipper::Unk09(void *a_pHit)
{
    if (((TUnk7F159554Hit *)a_pHit)->m_pObject != GetUnk08())
    {
        AGenericProjectile::Unk7F15D494(a_pHit);
        Unk05(1);
    }
}

TFLOAT AProjectileRipZipper::UnkStripped() { return -1.0f; }
