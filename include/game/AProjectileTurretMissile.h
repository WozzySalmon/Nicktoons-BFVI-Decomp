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
    AProjectileTurretMissile(TINT a_iUnk, const TCHAR *a_szName, TFLOAT a_fUnk);
    virtual ~AProjectileTurretMissile();
    virtual void Activate(ABaseEntity *a_pUnk);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pUnk);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pUnk);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pUnk);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pUnk);
    virtual TINT GetHitPacket() { return 6; }
    virtual void Disappear();


    AModelInstance *m_pUnk2E0;
    TINT m_iUnk2E4;
    TFLOAT m_fUnk2E8;
};

#endif
