#ifndef GAME_APROJECTILEGROUNDERUPTION_H
#define GAME_APROJECTILEGROUNDERUPTION_H

#include "game/AFXCompositionInstance.h"
#include "game/AGenericProjectile.h"

// A line of eruptions that runs along the ground (0x710 bytes). Code in
// game/AProjectileGroundEruption.cpp.
class AProjectileGroundEruption : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    enum { NUM_EFFECTS = 5 };

    AProjectileGroundEruption(const TCHAR *a_szEffect = "FXC_TurfGruntMelee", TINT a_iType = 5);
    virtual ~AProjectileGroundEruption();
    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Deactivate(TBOOL a_bExplode);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);

    void SetTarget(const TVector4 &a_rcTarget) TSTRIPPED;

    TBOOL FollowGround(TFLOAT a_fDeltaTime);
    void Erupt();
    void Stop(TBOOL a_bExplode);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    AFXCompositionInstance m_aEffects[NUM_EFFECTS]; // 0x2E0
    TINT m_iEffect;                       // 0x6F0: the last one started
    TFLOAT m_fTimeLeft;                   // 0x6F4
    TFLOAT m_fDistance;                   // 0x6F8: since the last eruption
    TBOOL m_bStopped;                     // 0x6FC
    TVector4 m_vTarget;                   // 0x700: of the ooze turf grunt's
};

inline void AProjectileGroundEruption::SetTarget(const TVector4 &a_rcTarget) { m_vTarget = a_rcTarget; }

#endif
