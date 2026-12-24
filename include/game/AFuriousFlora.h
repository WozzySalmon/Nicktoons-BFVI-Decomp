#ifndef GAME_AFURIOUSFLORA_H
#define GAME_AFURIOUSFLORA_H

#include "game/AEnemy.h"

class AProjectileSeedPod;
struct AFuriousFloraData;

// A plant that bites, and spits seeds from afar (0x200 bytes). Code in
// game/AFuriousFlora.cpp.
class AFuriousFlora : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_BiteStart = 19,
        STATE_Bite = 20,
        STATE_BiteEnd = 21,
        STATE_SpitStart = 22,
        STATE_SpitLoad = 23,
        STATE_Spit = 24
    };

    AFuriousFlora();
    virtual ~AFuriousFlora();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void Create();
    virtual void OnDataLoad();
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TINT GetMaxLife();
    virtual void OnRecoil(TINT a_iRecoil);
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TFLOAT GetRecoilFactor();
    virtual void InitIdleState();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual void InitDeathState();
    virtual TINT GetSquad();
    virtual void OnDeath(const AEntityIOPacket &a_rcPacket);
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetWidthScale();
    virtual TFLOAT GetSeedPodRadius();
    virtual void HitMelee();
    virtual void ThrowProjectile();
    virtual TINT GetProjectileType();

    // Moves the seed pod with its hand.
    void UpdateProjectile();
    void RemoveProjectile() TSTRIPPED;
    AFuriousFloraData *GetData() const TSTRIPPED;

    TINT m_iHandNode;                  // 0x1F0
    AProjectileSeedPod *m_pProjectile; // 0x1F4: the one it is going to spit
};

inline AFuriousFloraData *AFuriousFlora::GetData() const { return (AFuriousFloraData *)GetTypeData(); }

#endif
