// Unit 0x7F168020-0x7F168098: ASandGruntBall, the ball a sand grunt throws.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AModelProjectile.h"

// The ball a sand grunt throws.
class ASandGruntBall : public AModelProjectile {
public:
    ASandGruntBall();
    virtual ~ASandGruntBall();
};

ASandGruntBall::ASandGruntBall()
    : AModelProjectile(0, "sandgrunt_ball.trb")
{
}

ASandGruntBall::~ASandGruntBall() {}
