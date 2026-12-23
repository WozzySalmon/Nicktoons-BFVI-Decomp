// Registers class AProjectilePeeler.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/TUnk7F15C758.h"
#include "game/AGenericProjectile.h"

class AProjectilePeeler;

class AProjectilePeeler : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePeeler();

    AProjectilePeeler() __asm__("fn_7F1592D4");

    virtual void Unk03(void *a_pArg) __asm__("fn_7F159378");
    virtual void Unk04(float a_fValue) __asm__("fn_7F1593BC");
    virtual void Unk06(void *a_pUnk) __asm__("fn_7F1593DC");
    virtual void Unk07(void *a_pArg) __asm__("fn_7F1593FC");
    virtual void Unk09(void *a_pArg) __asm__("fn_7F159430");

    void Reset() __asm__("fn_7F159398");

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

void AProjectilePeeler::Unk03(void *a_pArg) { AGenericProjectile::Unk03(a_pArg); }

void AProjectilePeeler::Reset() { AGenericProjectile::Unk05(1); }

void AProjectilePeeler::Unk04(float a_fValue) { AGenericProjectile::Unk04(a_fValue); }

void AProjectilePeeler::Unk06(void *a_pUnk) { Reset(); }

void AProjectilePeeler::Unk07(void *a_pArg)
{
    AGenericProjectile::Unk7F15D494(a_pArg);
    Reset();
}

void AProjectilePeeler::Unk09(void *a_pArg)
{
    AGenericProjectile::Unk7F15D494(a_pArg);
    Reset();
}
