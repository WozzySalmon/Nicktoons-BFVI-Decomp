#ifndef GAME_AGENERICPROJECTILE_H
#define GAME_AGENERICPROJECTILE_H

#include "game/AFXCompositionInstance.h"
#include "game/AProjectile.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileCollision.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TParticleEffectInstance;

// The projectile most others are made from (0x2E0 bytes): it flies with a
// speed, hits what its collision finds, and plays the effects of its type.
// Code in game/AGenericProjectile.cpp.
class AGenericProjectile : public AProjectile {
    TDECLARE_CLASS();

public:
    enum FLAG {
        FLAG_Collides = 0x1,
        FLAG_HasLifetime = 0x2,
        FLAG_DamageBoost = 0x4, // sent with its hits
        FLAG_NoParticles = 0x8
    };

    enum FX {
        FX_Flying,
        FX_Launch,
        FX_Hit,
        FX_Count
    };

    AGenericProjectile(TINT a_iType, AProjectileCollision *a_pCollision);
    virtual ~AGenericProjectile();
    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Deactivate(TBOOL a_bExplode);
    // What it hits.
    virtual void OnHitWorld(AProjectileHit *a_pHit) {}
    virtual void OnHitEnemy(AProjectileHit *a_pHit) {}
    virtual void OnHitPlayer(AProjectileHit *a_pHit) {}
    virtual void OnHitEntity(AProjectileHit *a_pHit) {}
    // The packet its hits are sent with; it depends on who fired it.
    virtual TINT GetHitPacket();

    // Hurts an entity.
    void HitEntity(AProjectileHit *a_pHit);
    void Damage(ABaseEntity *a_pEntity);
    // Hurts everything in its radius.
    void DamageAround(const TVector4 &a_rcPosition);
    void StartParticleEffect();
    // The particle effect's callback when it ends.
    static void ParticleEffectFinished(TParticleEffectInstance *a_pEffect, AGenericProjectile *a_pProjectile);

    ABaseEntity *GetOwner() const TSTRIPPED;
    const TVector4 &GetPosition() const TSTRIPPED;
    const TVector4 &GetVelocity() const TSTRIPPED;
    TBOOL HasFlag(TUINT a_uiFlag) const TSTRIPPED;
    // Its position, turned to where it flies.
    void GetMatrix(TMatrix44 &a_rMatrix) const TSTRIPPED;
    void SetPosition(const TVector4 &a_rcPosition) TSTRIPPED;
    void SetVelocity(const TVector4 &a_rcVelocity) TSTRIPPED;
    void SetAcceleration(const TVector4 &a_rcAcceleration) TSTRIPPED;
    void SetAttackType(TINT a_iType) TSTRIPPED;

    ABaseEntity *m_pOwner;                  // 0x8
    TFLOAT m_fTime;                         // 0xC: how long it flies; negative: it doesn't
    TFLOAT m_fLifetime;                     // 0x10
    TVector4 m_vPosition;                   // 0x20
    TVector4 m_vVelocity;                   // 0x30
    TVector4 m_vAcceleration;               // 0x40
    AProjectileCollision *m_pCollision;             // 0x50
    TINT m_iAttackType;                     // 0x54
    TINT m_iDamage;                         // 0x58
    TINT m_iRecoil;                         // 0x5C
    TFLOAT m_fRadius;                       // 0x60: of DamageAround
    TUINT m_uiProjectileFlags;              // 0x64
    AProjectileManager::Data::Type *m_pData; // 0x68
    TParticleEffectInstance *m_pEffect;     // 0x6C
    AFXCompositionInstance m_aFX[FX_Count]; // 0x70
};

inline ABaseEntity *AGenericProjectile::GetOwner() const { return m_pOwner; }
inline const TVector4 &AGenericProjectile::GetPosition() const { return m_vPosition; }
inline const TVector4 &AGenericProjectile::GetVelocity() const { return m_vVelocity; }
inline TBOOL AGenericProjectile::HasFlag(TUINT a_uiFlag) const { return (m_uiProjectileFlags & a_uiFlag) != 0; }
inline void AGenericProjectile::SetPosition(const TVector4 &a_rcPosition) { m_vPosition = a_rcPosition; }
inline void AGenericProjectile::SetVelocity(const TVector4 &a_rcVelocity) { m_vVelocity = a_rcVelocity; }
inline void AGenericProjectile::SetAcceleration(const TVector4 &a_rcAcceleration) { m_vAcceleration = a_rcAcceleration; }

inline void AGenericProjectile::SetAttackType(TINT a_iType) { m_iAttackType = a_iType; }

inline void AGenericProjectile::GetMatrix(TMatrix44 &a_rMatrix) const
{
    a_rMatrix.GetTranslation() = GetPosition();
    TVector4 vDirection = GetVelocity();
    vDirection.Normalise();
    a_rMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
}

#endif
