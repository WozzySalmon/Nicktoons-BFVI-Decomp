// Unit 0x7F168020-0x7F168098: TUnk7F168020, the ball a sand grunt throws.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/TUnk7F158A78.h"

// The ball a sand grunt throws.
class TUnk7F168020 : public TUnk7F158A78 {
public:
    TUnk7F168020();
    virtual ~TUnk7F168020();
};

TUnk7F168020::TUnk7F168020()
    : TUnk7F158A78(0, "sandgrunt_ball.trb")
{
}

TUnk7F168020::~TUnk7F168020() {}
