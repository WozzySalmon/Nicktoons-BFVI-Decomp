// AGenericProjectile, the projectile most others are made from, and the
// collisions it can have: a ray, a box or a sphere.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AGenericProjectile.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TMathConstants.h"


TDEFINE_CLASS_NORUNTIME(AGenericProjectile, AProjectile, 0x0, 1);

AProjectileCollision::AProjectileCollision(AGenericProjectile *a_pOwner, TINT a_iMask, TINT a_iFlags)
{
    m_pOwner = a_pOwner;
    m_iFlags = a_iFlags;
    m_iMask = a_iMask;
}

void AProjectileCollision::CheckMove(const TVector4 &a_rcFrom, const TVector4 &a_rcTo)
{
    if (TVector4::DistanceSq(a_rcFrom, a_rcTo) < g_fEpsilon)
        return;
    AProjectileHit oResult;
    if (Collide(a_rcFrom, a_rcTo, oResult)) {
        if (oResult.m_pEntity) {
            if (oResult.m_pEntity->GetFlags() & AEntityFlags::FLAG_Player)
                m_pOwner->OnHitPlayer(&oResult);
            else if (oResult.m_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) == TTRUE)
                m_pOwner->OnHitEnemy(&oResult);
            else
                m_pOwner->OnHitEntity(&oResult);
        } else
            m_pOwner->OnHitWorld(&oResult);
    }
}

TBOOL AProjectileBoxCollision::Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult)
{
    TVector4 vDirection = a_rcTo - a_rcFrom;
    TFLOAT fDistance = vDirection.NormaliseMag();
    TVector4 vNormal;
    TFLOAT fStep = 0.0f;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptAABB(a_rcFrom, m_vHalfSize, vDirection, fDistance, vNormal, 0.0f, fStep, TNULL,
                                                                 TNULL, m_iMask, m_iFlags, 0x27);
    if (pHit) {
        a_rResult.m_pEntity = pHit->GetEntity();
        a_rResult.m_vPosition = a_rcFrom + vDirection * fDistance;
        a_rResult.m_vDirection = vNormal;
        return TTRUE;
    }
    return TFALSE;
}

AProjectileSphereCollision::AProjectileSphereCollision(AGenericProjectile *a_pOwner, TFLOAT a_fRadius, TINT a_iMask, TINT a_iFlags)
    : AProjectileCollision(a_pOwner, a_iMask, a_iFlags), m_fRadius(a_fRadius)
{
}

TBOOL AProjectileSphereCollision::Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult)
{
    TVector4 vDirection = a_rcTo - a_rcFrom;
    TFLOAT fDistance = vDirection.NormaliseMag();
    TVector4 vNormal;
    TFLOAT fStep = 0.0f;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptSphere(a_rcFrom, m_fRadius, vDirection, fDistance, &vNormal, 0.0f, &fStep, TNULL,
                                                                 TNULL, m_iMask, m_iFlags, 0x27);
    if (pHit) {
        a_rResult.m_pEntity = pHit->GetEntity();
        a_rResult.m_vPosition = a_rcFrom + vDirection * fDistance;
        a_rResult.m_vDirection = vNormal;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AProjectileRayCollision::Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult)
{
    TVector4 vDirection = a_rcTo - a_rcFrom;
    TFLOAT fDistance = vDirection.NormaliseMag();
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(a_rcFrom, vDirection, fDistance, TNULL, TNULL, m_iFlags, m_iMask, 0x27);
    if (pHit) {
        a_rResult.m_pEntity = pHit->GetEntity();
        a_rResult.m_vPosition = a_rcFrom + vDirection * fDistance;
        a_rResult.m_vDirection = TVector4::VEC_POSZ;
        return TTRUE;
    }
    return TFALSE;
}

AGenericProjectile::AGenericProjectile(TINT a_iType, AProjectileCollision *a_pCollision)
    : m_fTime(-1.0f), m_fLifetime(8.0f), m_vPosition(TVector4::VEC_ZERO), m_vVelocity(TVector4::VEC_ZERO), m_vAcceleration(TVector4::VEC_ZERO),
      m_pCollision(a_pCollision), m_iAttackType(0), m_iDamage(0), m_iRecoil(0), m_fRadius(0.0f),
      m_uiProjectileFlags(FLAG_Collides | FLAG_HasLifetime), m_pEffect(TNULL)
{
    m_pData = &AProjectileManager::GetSingleton()->m_pData->m_aTypes[a_iType];
    if (m_pData->m_szFlyingFX)
        m_aFX[FX_Flying].Initialize(m_pData->m_szFlyingFX);
    if (m_pData->m_szLaunchFX)
        m_aFX[FX_Launch].Initialize(m_pData->m_szLaunchFX);
    if (m_pData->m_szHitFX)
        m_aFX[FX_Hit].Initialize(m_pData->m_szHitFX);
}

AGenericProjectile::~AGenericProjectile()
{
    if (m_pCollision)
        delete m_pCollision;
}

void AGenericProjectile::Activate(ABaseEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_fTime = 0.0f;
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    if ((m_vVelocity == TVector4::VEC_ZERO) != TTRUE) {
        TVector4 vDirection = m_vVelocity;
        vDirection.Normalise();
        if (TVector4::DotProduct3(vDirection, TVector4::VEC_NEGY) < 0.9f)
            oTransform.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    }
    oTransform.SetTranslation(m_vPosition);
    if (m_pData->m_szLaunchFX)
        m_aFX[FX_Launch].TriggerEffect(oTransform);
    if (m_pData->m_szFlyingFX)
        m_aFX[FX_Flying].TriggerEffect(oTransform);
    if (m_pData->m_szParticleEffect && !HasFlag(FLAG_NoParticles))
        StartParticleEffect();
    m_uiFlags |= 1;
}

void AGenericProjectile::Tick(TFLOAT a_fDeltaTime)
{
    TBOOL bActive = TFALSE;
    if (m_fTime >= 0.0f || !m_aFX[FX_Hit].IsFinished() || !m_aFX[FX_Flying].IsFinished() || !m_aFX[FX_Launch].IsFinished())
        bActive = TTRUE;
    if (bActive)
        m_uiFlags |= 1;
    else
        m_uiFlags &= ~1;
    if (m_fTime < 0.0f) {
        m_aFX[FX_Hit].Update(a_fDeltaTime);
        m_aFX[FX_Flying].Update(a_fDeltaTime);
        m_aFX[FX_Launch].Update(a_fDeltaTime);
        return;
    }
    if (HasFlag(FLAG_HasLifetime) == TTRUE) {
        m_fTime += a_fDeltaTime;
        if (m_fTime > m_fLifetime)
            Deactivate(TTRUE);
    }
    m_vVelocity += m_vAcceleration * a_fDeltaTime;
    TVector4 vOld = m_vPosition;
    m_vPosition += m_vVelocity * a_fDeltaTime;
    if (m_pCollision && HasFlag(FLAG_Collides) == TTRUE)
        m_pCollision->CheckMove(vOld, m_vPosition);
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    oTransform.SetTranslation(m_vPosition);
    m_aFX[FX_Flying].SetTransform(oTransform);
    if (m_pEffect)
        m_pEffect->SetTransform(oTransform);
    m_aFX[FX_Flying].Update(a_fDeltaTime);
    m_aFX[FX_Launch].Update(a_fDeltaTime);
}

void AGenericProjectile::Deactivate(TBOOL a_bExplode)
{
    if (a_bExplode && m_fTime >= 0.0f && m_pData->m_szHitFX) {
        TMatrix44 oTransform = TMatrix44::IDENTITY;
        oTransform.SetTranslation(m_vPosition);
        m_aFX[FX_Hit].TriggerEffect(oTransform);
    }
    if (m_pData->m_szFlyingFX)
        m_aFX[FX_Flying].StopInterrupt();
    if (m_pEffect) {
        m_pEffect->StopLooping();
        m_pEffect->Stop();
        m_pEffect = TNULL;
    }
    m_fTime = -1.0f;
    m_fLifetime = 8.0f;
    m_vVelocity = TVector4::VEC_ZERO;
    m_vAcceleration = TVector4::VEC_ZERO;
    m_iDamage = 0;
    m_iRecoil = 0;
    m_fRadius = 0.0f;
    m_iAttackType = AAttackMessage::ATTACK_Other;
    m_uiProjectileFlags &= ~FLAG_DamageBoost;
}

void AGenericProjectile::HitEntity(AProjectileHit *a_pHit)
{
    Damage(a_pHit->m_pEntity);
}

void AGenericProjectile::Damage(ABaseEntity *a_pEntity)
{
    TVector4 vDirection = a_pEntity->GetPosition() - GetPosition();
    vDirection.NormaliseXZ();
    AAttackMessage oHit(m_iAttackType, m_vPosition, m_iDamage, m_iRecoil, vDirection, HasFlag(FLAG_DamageBoost));
    AEntityIOPacket oPacket(GetHitPacket(), &oHit);
    a_pEntity->HandleEntityIO(m_pOwner, oPacket);
}

TINT AGenericProjectile::GetHitPacket()
{
    if (m_pOwner->GetFlags() & AEntityFlags::FLAG_Player)
        return 5;
    return m_pOwner->IsFlagged(AEntityFlags::FLAG_Enemy) ? 6 : 7;
}

void AGenericProjectile::StartParticleEffect()
{
    if (m_pData->m_szParticleEffect && !m_pEffect && m_pData->m_iParticleEffect >= 0 && AStaticCVars::cvEnableParticles.GetBool() == TTRUE) {
        TMatrix44 oTransform = TMatrix44::IDENTITY;
        oTransform.SetTranslation(m_vPosition);
        TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->GetEffectManager();
        m_pEffect = pManager->StartEffect(pManager->GetEffect(m_pData->m_iParticleEffect));
        if (m_pEffect) {
            m_pEffect->SetFinishedCallback((TParticleEffectInstance::t_FinishedCallback)ParticleEffectFinished, this);
            m_pEffect->SetTransform(oTransform);
        }
    }
}

void AGenericProjectile::ParticleEffectFinished(TParticleEffectInstance *a_pEffect, AGenericProjectile *a_pProjectile)
{
    if (a_pProjectile->m_pEffect == a_pEffect)
        a_pProjectile->m_pEffect = TNULL;
}

void AGenericProjectile::DamageAround(const TVector4 &a_rcPosition)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(a_rcPosition, m_fRadius, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (m_pOwner == pEntity || !pEntity->GetCollisionObject())
            continue;
        if (!pEntity->GetCollisionObject()->IsInGroup(m_pOwner->GetCollisionMask()))
            continue;
        if ((m_pOwner->GetFlags() & AEntityFlags::FLAG_Player) && !pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) && !pEntity->IsFlagged(AEntityFlags::FLAG_Boss))
            continue;
        if (m_pOwner->IsFlagged(AEntityFlags::FLAG_Enemy) && !(pEntity->GetFlags() & AEntityFlags::FLAG_Player))
            continue;
        TVector4 vDirection = pEntity->GetPosition() - a_rcPosition;
        TFLOAT fDistance = vDirection.Magnitude() - pEntity->m_fEntityRadius;
        if (fDistance > m_fRadius)
            continue;
        vDirection.NormaliseXZ();
        AAttackMessage oHit(m_iAttackType, GetPosition() + vDirection * fDistance, m_iDamage, m_iRecoil, vDirection, 0);
        TINT iPacket;
        if (m_pOwner->GetFlags() & AEntityFlags::FLAG_Player)
            iPacket = 5;
        else
            iPacket = m_pOwner->IsFlagged(AEntityFlags::FLAG_Enemy) ? 6 : 7;
        AEntityIOPacket oPacket(iPacket, &oHit);
        pEntity->HandleEntityIO(m_pOwner, oPacket);
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AGenericProjectile_Stripped()
{
    return -1.0f;
}
