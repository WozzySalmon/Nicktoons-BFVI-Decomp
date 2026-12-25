// Unit 0x7F167CB0-0x7F167D28: ASandGruntBall2, another ball of a sand grunt.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AModelProjectile.h"
#include "game/ASandGruntBall2.h"

ASandGruntBall2::ASandGruntBall2()
    : AModelProjectile(0x12, "sandgrunt_ball.trb")
{
}

ASandGruntBall2::~ASandGruntBall2() {}
