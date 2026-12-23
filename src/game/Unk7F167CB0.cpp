// Unit 0x7F167CB0-0x7F167D28: TUnk7F167CB0, another ball of a sand grunt.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F158A78.h"

class TUnk7F167CB0 : public TUnk7F158A78 {
public:
    TUnk7F167CB0();
    virtual ~TUnk7F167CB0();
};

TUnk7F167CB0::TUnk7F167CB0()
    : TUnk7F158A78(0x12, "sandgrunt_ball.trb")
{
}

TUnk7F167CB0::~TUnk7F167CB0() {}
