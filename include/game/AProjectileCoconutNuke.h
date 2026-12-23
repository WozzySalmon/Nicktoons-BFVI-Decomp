#ifndef GAME_APROJECTILECOCONUTNUKE_H
#define GAME_APROJECTILECOCONUTNUKE_H

#include "game/AGenericProjectile.h"

class AModelInstance;

// What a catapult shoots (0x2F0 bytes). Code in game/Unk7F156850.cpp.
class AProjectileCoconutNuke : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileCoconutNuke();
    virtual ~AProjectileCoconutNuke();
    virtual void Deactivate(TBOOL a_bExplode);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Fire(ABaseEntity *a_pOwner, TFLOAT a_fRadius);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    AModelInstance *m_pModel; // 0x2E0
};

#endif
