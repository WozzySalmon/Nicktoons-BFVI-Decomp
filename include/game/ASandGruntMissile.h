#ifndef GAME_ASANDGRUNTMISSILE_H
#define GAME_ASANDGRUNTMISSILE_H

#include "game/ASandGrunt.h"

struct ASandGruntMissileData;
class AModelProjectile;

// A sand grunt that throws projectiles (0x230 bytes). Code in
// game/ASandGruntMissile.cpp.
class ASandGruntMissile : public ASandGrunt {
    TDECLARE_CLASS();

public:
    enum {
        STATE_AttackStart = 23,
        STATE_Attack = 24,
        STATE_ReloadStart = 25,
        STATE_Reload = 26,
        STATE_Fidget2 = 27
    };

    ASandGruntMissile();
    virtual ~ASandGruntMissile();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void Create();
    virtual void OnDataLoad();
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetRecoilFactor();
    virtual void InitIdleState();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual void InitRecoilState();
    virtual TINT GetSquad();
    virtual void OnDeath(const AEntityIOPacket &a_rcPacket);
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetWidthScale();
    virtual TINT GetProjectileType(); // PROJECTILETYPE
    virtual void SetupProjectile();
    // At its selected enemy.
    virtual void ThrowProjectile();

    // Moves the projectile with its hand.
    void UpdateProjectile();
    void InitReloadState();
    TBOOL UpdateReloadState(TFLOAT a_fDeltaTime);
    TBOOL IsLoaded() const TSTRIPPED;
    void RemoveProjectile() TSTRIPPED;
    ASandGruntMissileData *GetData() const TSTRIPPED;

    TINT m_iHandNode;            // 0x220
    AModelProjectile *m_pProjectile; // 0x224: the one in its hand
};

inline TBOOL ASandGruntMissile::IsLoaded() const { return m_pProjectile != TNULL; }
inline ASandGruntMissileData *ASandGruntMissile::GetData() const { return (ASandGruntMissileData *)GetTypeData(); }

#endif
