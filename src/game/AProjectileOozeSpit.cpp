// Registers class AProjectileOozeSpit.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"
#include "game/AEntityHash.h"

class AProjectileOozeSpit : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileOozeSpit();

    AProjectileOozeSpit();

    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    virtual TINT GetHitPacket();
};

TClass AProjectileOozeSpit::ms_oClass("AProjectileOozeSpit", &AGenericProjectile::ms_oClass, AProjectileOozeSpit::CreateTObject, AProjectileOozeSpit::CreateTObjectInPlace,
                       AProjectileOozeSpit::InitialiseClass, AProjectileOozeSpit::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileOozeSpit), 16);

TClass *AProjectileOozeSpit::GetClass() const { return &ms_oClass; }

TObject *AProjectileOozeSpit::CreateTObject() { return (TObject *)new AProjectileOozeSpit(); }

TObject *AProjectileOozeSpit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileOozeSpit(); }

void AProjectileOozeSpit::InitialiseClass() {}

void AProjectileOozeSpit::DeinitialiseClass() {}

AProjectileOozeSpit::AProjectileOozeSpit()
    : AGenericProjectile(6, new AProjectileSphereCollision(this, 0.279f, -0x93, 0))
{
}

AProjectileOozeSpit::~AProjectileOozeSpit() {}

void AProjectileOozeSpit::OnHitWorld(AProjectileHit *a_pHit)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), 1.0f, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++)
        Damage(pResults[i].m_pEntity);
    Deactivate(TTRUE);
}

void AProjectileOozeSpit::OnHitPlayer(AProjectileHit *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Deactivate(TTRUE);
}

TINT AProjectileOozeSpit::GetHitPacket() { return 6; }
