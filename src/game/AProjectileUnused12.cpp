// Unit 0x7F168878-0x7F1688EC: a small projectile class.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AModelProjectile.h"

class AProjectileUnused12 : public AModelProjectile {
public:
    AProjectileUnused12();
    virtual ~AProjectileUnused12();
};

AProjectileUnused12::AProjectileUnused12() : AModelProjectile(12, TNULL) {}

AProjectileUnused12::~AProjectileUnused12() {}
