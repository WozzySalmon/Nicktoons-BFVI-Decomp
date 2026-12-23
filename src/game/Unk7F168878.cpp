// Unit 0x7F168878-0x7F1688EC: a small projectile class.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F158A78.h"

class TUnk7F168878 : public TUnk7F158A78 {
public:
    TUnk7F168878();
    virtual ~TUnk7F168878();
};

TUnk7F168878::TUnk7F168878() : TUnk7F158A78(12, TNULL) {}

TUnk7F168878::~TUnk7F168878() {}
