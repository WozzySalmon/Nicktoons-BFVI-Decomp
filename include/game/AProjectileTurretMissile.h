#ifndef GAME_APROJECTILETURRETMISSILE_H
#define GAME_APROJECTILETURRETMISSILE_H

#include "game/AGenericProjectile.h"
#include "toshi/TObject.h"

class AModelInstance;

class AProjectileTurretMissile : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    void UpdateModel();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
    AProjectileTurretMissile(TINT a_iType, const TCHAR *a_szName, TFLOAT a_fRadius);
    virtual ~AProjectileTurretMissile();
    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);
    virtual TINT GetHitPacket() { return 6; }
    virtual void Disappear();


    AModelInstance *m_pModelInstance;
    TINT m_iSequence;
    TFLOAT m_fLifeTime;
};

#endif
