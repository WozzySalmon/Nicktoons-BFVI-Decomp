#ifndef GAME_APROJECTILEOOZESPIT_H
#define GAME_APROJECTILEOOZESPIT_H

#include "game/AGenericProjectile.h"

class AProjectileOozeSpit : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileOozeSpit();

    AProjectileOozeSpit();

    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    virtual TINT GetHitPacket();
};

#endif
