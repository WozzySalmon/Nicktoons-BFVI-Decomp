// Unit 0x7F168878-0x7F1688EC: a small projectile class.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AModelProjectile.h"

class TUnk7F168878 : public AModelProjectile {
public:
    TUnk7F168878();
    virtual ~TUnk7F168878();
};

TUnk7F168878::TUnk7F168878() : AModelProjectile(12, TNULL) {}

TUnk7F168878::~TUnk7F168878() {}
