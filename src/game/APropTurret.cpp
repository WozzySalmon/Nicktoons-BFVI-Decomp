// Unit 0x7F12A6A4-0x7F12C39C: APropTurret.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TVector4.h"
#include "toshi/TModelSceneObject.h"
#include "game/ACollisionFunctor.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileManager.h"
#include "game/APropTurret.h"
#include "game/APropTurretBase.h"
#include "game/ARandom.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "game/APlayerManager.h"
#include "game/AAttackMessage.h"
#include "toshi/TMathConstants.h"


// Skips the enemies and the things that aren't visible when a turret looks for
// a player.
class TurretViewFunctor : public ACollisionFunctor {
public:
    virtual ~TurretViewFunctor() {}
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject)
    {
        if (a_pObject && a_pObject->m_pOwner && a_pObject->m_pOwner->IsA(&ABaseEntity::ms_oClass)) {
            ABaseEntity *pEntity = (ABaseEntity *)a_pObject->m_pOwner;
            return pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || !pEntity->IsFlagged(AEntityFlags::FLAG_Visible);
        }
        return TFALSE;
    }
};

// How many turrets there are for each kind of missile.
static TINT s_aiNumTurrets[APropTurret::NUM_MISSILES] = { 0, 0, 0 };

TDEFINE_CLASS(APropTurret, AProp, 0x10000, 16);

APropTurret::APropTurret()
    : m_iState(-1), m_fVisualRange(0.0f), m_pBase(TNULL), m_iMissileNode(-1), m_fMissileLag(0.0f), m_vDirection(TVector4::VEC_ZERO),
      m_fTurnSpeed(0.0f), m_pTarget(TNULL), m_vTarget(TVector4::VEC_ZERO), m_fReloadTime(1.0f), m_fNoAttackTime(0.0f), m_iDamage(0),
      m_iRecoil(0), m_iBurstShots(1), m_iBurstCount(0), m_fBurstTiming(0.5f), m_fBurstTime(0.0f), m_fIdleTime(0.0f),
      m_bStaysWhenDestroyed(TFALSE), m_bStopped(TFALSE), m_fDeathFlyDelay(-1.0f), m_fDeathYVelocity(-1.0f), m_oShadow(0, 1.0f)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
}

APropTurret::~APropTurret() { delete m_pBase; }

void APropTurret::ProcessParams(AEntityParams *a_pParams)
{
    AProp::ProcessParams(a_pParams);
    m_aiAnims[STATE_Idle] = CreateManualAnimation("idle");
    m_aiAnims[STATE_Fidget] = CreateManualAnimation("Fidget");
    m_aiAnims[STATE_StartAttack] = CreateManualAnimation("Attack_St");
    m_aiAnims[STATE_EndAttack] = CreateManualAnimation("Attack_Ed");
    m_aiAnims[STATE_Destroyed] = CreateManualAnimation("K-Down_St");
    m_iTurnLeftAnim = CreateManualAnimation("Turn_L");
    m_iTurnRightAnim = CreateManualAnimation("Turn_R");
    a_pParams->GetValue(&m_fVisualRange, "VisualRange");
    m_iMissileNode = GetModelComponent()->m_pModelInstance->GetNode("CH_Fish_Locator");
    a_pParams->GetValue(&m_fMissileVelocity, "MissileVelocity");
    a_pParams->GetValue(&m_fMissileMass, "MissileMass");
    a_pParams->GetValue(&m_fMissileLag, "MissileLag");
    TINT iMissileType;
    a_pParams->GetValue(&iMissileType, "MissileType");
    m_iMissileType = iMissileType;
    s_aiNumTurrets[m_iMissileType]++;
    a_pParams->GetValue(&m_iDamage, "Damage");
    a_pParams->GetValue(&m_iRecoil, "Recoil");
    a_pParams->GetValue(&m_iBurstShots, "BurstShots");
    a_pParams->GetValue(&m_fBurstTiming, "BurstTiming");
    if (m_iBurstShots > 1) {
        m_aiAnims[STATE_StartBurst] = CreateManualAnimation("Attack2_St");
        m_aiAnims[STATE_EndBurst] = CreateManualAnimation("Attack2_Ed");
    }
    a_pParams->GetValue(&m_fDeathFlyDelay, "DeathFlyDelay");
    a_pParams->GetValue(&m_fDeathYVelocity, "DeathYVelocity");
    const TCHAR *szTurretBaseMesh;
    a_pParams->GetValue(&szTurretBaseMesh, "TurretBaseMesh");
    if (szTurretBaseMesh[0] != '\0') {
        m_pBase = new APropTurretBase(szTurretBaseMesh);
    }
}

void APropTurret::PostCreate()
{
    SetBBox(TVector4(0.5f, 0.8f, 0.5f));
    GetCollisionObject()->m_uiFlags80 &= ~ACollisionObject::FLAG_ORIENTED;
    TINT iType = PROJECTILETYPE_TurretFish;
    for (TINT i = 0; i < NUM_MISSILES; i++) {
        if (s_aiNumTurrets[i] > 0) {
            switch (i) {
                case MISSILE_Fish:
                    iType = PROJECTILETYPE_TurretFish;
                    break;
                case MISSILE_Ooze:
                    iType = PROJECTILETYPE_TurretOoze;
                    break;
                case MISSILE_Crystal:
                    iType = PROJECTILETYPE_TurretCrystal;
                    break;
            }
            AProjectileManager::GetSingleton()->InitPool(iType, s_aiNumTurrets[i] * 2);
            s_aiNumTurrets[i] = 0;
        }
    }
    AProp::PostCreate();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropTurret_Stripped1() { return 1.0f; }

void APropTurret::Tick(TFLOAT a_fDeltaTime)
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High || m_bStopped == TTRUE || m_iState == STATE_Hidden)
        return;
    AProp::Tick(a_fDeltaTime);
    m_fNoAttackTime -= a_fDeltaTime;
    UpdateAnimation(a_fDeltaTime);
    Turn(a_fDeltaTime);
    UpdateState(a_fDeltaTime);
    if (IsFlagged(AEntityFlags::FLAG_Visible))
        m_oShadow.Update(GetPosition(), GetCollisionObject(), IsFlagged(AEntityFlags::FLAG_Moved));
}

void APropTurret::UpdateState(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
        case STATE_StartAttack:
        case STATE_StartBurst:
            if (GetTimeInState() + m_fMissileLag <= GetAnimationLength())
                FindTarget();
            break;
        case STATE_Destroyed: {
            TFLOAT fTime = GetTimeInState();
            if (fTime > 1.0f) {
                TFLOAT fOpacity = 1.0f - (fTime - 1.0f) / (GetAnimationLength() - 1.0f);
                GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(fOpacity);
            }
            if (m_fDeathFlyDelay != -1.0f && m_fDeathYVelocity != -1.0f && fTime > m_fDeathFlyDelay) {
                TVector4 vPosition = m_oMatrix.GetTranslation();
                TVector4 vUp = m_oMatrix.AsBasisVector4(BASISVECTOR_UP);
                vUp.Normalise();
                vUp.Multiply(m_fDeathYVelocity * a_fDeltaTime);
                vPosition -= vUp;
                SetPosition(vPosition);
            }
            break;
        }
        case STATE_EndBurst:
            if (m_iBurstCount < m_iBurstShots) {
                if (m_fBurstTime + m_fMissileLag <= m_fBurstTiming)
                    FindTarget();
                m_fBurstTime += a_fDeltaTime;
                if (m_fBurstTime >= m_fBurstTiming) {
                    TMatrix44 oMatrix;
                    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iMissileNode, &oMatrix);
                    TVector4 vPosition = oMatrix.GetTranslation();
                    Shoot(vPosition);
                    m_iBurstCount++;
                    m_fBurstTime = 0.0f;
                }
            }
            break;
        case STATE_EndAttack:
        case STATE_Hidden:
            break;
        default:
            if (FindTarget()) {
                UpdateDirection();
                if (m_fNoAttackTime <= 0.0f) {
                    if (m_iBurstShots > 1)
                        SetState(STATE_StartBurst);
                    else
                        SetState(STATE_StartAttack);
                }
            }
            break;
    }
}

TBOOL APropTurret::FindTarget()
{
    m_pTarget = APlayerManager::ms_pSingleton->GetClosestCharacter(GetPosition(), TTRUE);
    if (!m_pTarget)
        return TFALSE;
    if (TVector4::DistanceSq(m_pTarget->GetPosition(), GetPosition()) > m_fVisualRange * m_fVisualRange) {
        m_pTarget = TNULL;
        return TFALSE;
    }
    TVector4 vEye = GetPosition();
    vEye.y -= GetCollisionObject()->m_vHalfSize.y * 2.0f;
    TVector4 vDirection = m_pTarget->GetEyePosition() - vEye;
    vDirection.Normalise();
    TurretViewFunctor oFunctor;
    TFLOAT fDistance = m_fVisualRange;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(vEye, vDirection, fDistance, GetCollisionObject(), &oFunctor, 0, -0xB1, 0x27);
    if (pHit && pHit->m_pOwner != m_pTarget) {
        m_pTarget = TNULL;
        return TFALSE;
    }
    m_vTarget = m_pTarget->GetCollisionObject()->GetCenter();
    return TTRUE;
}

void APropTurret::SetState(TINT a_iState)
{
    if (a_iState == m_iState)
        return;
    m_iState = a_iState;
    TINT iAnim = m_aiAnims[a_iState];
    if (iAnim == -1 && !m_bStaysWhenDestroyed) {
        m_iState = STATE_Idle;
        iAnim = m_aiAnims[m_iState];
    }
    AddManualAnimation(iAnim, 0.0f, 0.15f, 1.0f, 1.0f);
    ABaseEntity::SetState(m_iState);
    switch (m_iState) {
        case STATE_StartAttack:
        case STATE_StartBurst:
        case STATE_EndBurst:
            FindTarget();
        case STATE_Idle:
            m_fIdleTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(4.0f, 7.0f);
            break;
        case STATE_Destroyed:
            if (!m_bStaysWhenDestroyed)
                SetHash(0);
            break;
    }
}

void APropTurret::SetPosition(const TVector4 &a_rcPosition)
{
    if (m_pBase) {
        m_pBase->SetPosition(a_rcPosition);
        AProp::SetPosition(m_pBase->GetTurretPosition());
    } else {
        AProp::SetPosition(a_rcPosition);
    }
}

void APropTurret::Shoot(const TVector4 &a_rcPosition)
{
    TINT iType = PROJECTILETYPE_TurretFish;
    switch (m_iMissileType) {
        case MISSILE_Fish:
            iType = PROJECTILETYPE_TurretFish;
            break;
        case MISSILE_Ooze:
            iType = PROJECTILETYPE_TurretOoze;
            break;
        case MISSILE_Crystal:
            iType = PROJECTILETYPE_TurretCrystal;
            break;
    }
    if (m_iMissileType != MISSILE_Fish && m_pTarget) {
        // At the side of the target that is closer.
        TVector4 vToTurret = GetPosition() - m_vTarget;
        vToTurret.NormaliseXZ();
        vToTurret.Multiply(m_pTarget->m_fEntityRadius);
        vToTurret.y += m_pTarget->GetHalfSize().y;
        m_vTarget += vToTurret;
    }
    TFLOAT fTime = TVector4::DistanceXZ(a_rcPosition, m_vTarget) / m_fMissileVelocity;
    TFLOAT fGravity = m_fMissileMass * 9.8f;
    TFLOAT fHalf = fTime * 0.5f;
    TFLOAT fDrop = fGravity * fHalf * fTime;
    TVector4 vVelocity = m_vDirection;
    vVelocity.Multiply(m_fMissileVelocity);
    vVelocity.y = (m_vTarget.y - a_rcPosition.y - fDrop) / fTime;
    vVelocity.y = TMath::Max(vVelocity.y, -m_fMissileVelocity);
    vVelocity.y = TMath::Min(vVelocity.y, m_fMissileVelocity);
    AGenericProjectile *pMissile = (AGenericProjectile *)AProjectileManager::GetSingleton()->CreateProjectile(iType);
    if (pMissile) {
        pMissile->SetPosition(a_rcPosition);
        pMissile->SetVelocity(vVelocity);
        pMissile->SetAcceleration(TVector4(0.0f, fGravity, 0.0f));
        pMissile->SetAttackType(AAttackMessage::ATTACK_TurretMissile);
        pMissile->m_iDamage = m_iDamage;
        pMissile->m_iRecoil = m_iRecoil;
        pMissile->Activate(this);
        pMissile->m_uiProjectileFlags |= AGenericProjectile::FLAG_Collides | AGenericProjectile::FLAG_HasLifetime;
    }
}

void APropTurret::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack)
        SetState(STATE_Destroyed);
}

void APropTurret::UpdateAnimation(TFLOAT a_fDeltaTime)
{
    if (m_pTarget && m_iState != STATE_Destroyed)
        UpdateDirection();
    if (GetPlayingManualAnimation())
        return;
    switch (m_iState) {
        case STATE_Idle:
            m_fIdleTime -= a_fDeltaTime;
            if (m_fIdleTime < 0.0f)
                SetState(STATE_Fidget);
            break;
        case STATE_Fidget:
            if (IsManualAnimationFinished(m_aiAnims[STATE_Fidget]))
                SetState(STATE_Idle);
            break;
        case STATE_StartAttack: {
            SetState(STATE_EndAttack);
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iMissileNode, &oMatrix);
            TVector4 vPosition = oMatrix.GetTranslation();
            Shoot(vPosition);
            break;
        }
        case STATE_Destroyed:
            Hide();
            break;
        case STATE_StartBurst: {
            SetState(STATE_EndBurst);
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iMissileNode, &oMatrix);
            TVector4 vPosition = oMatrix.GetTranslation();
            Shoot(vPosition);
            m_iBurstCount = 1;
            m_fBurstTime = 0.0f;
            break;
        }
        case STATE_Hidden:
            break;
        case STATE_EndAttack:
        case STATE_EndBurst:
            m_fNoAttackTime = m_fReloadTime;
            m_iBurstCount = 0;
            m_fTurnSpeed = 0.0f;
            m_fBurstTime = 0.0f;
        default:
            SetState(STATE_Idle);
            break;
    }
}

void APropTurret::Hide()
{
    m_iState = STATE_Hidden;
    m_vTarget = TVector4::VEC_ZERO;
    SetHash(0);
    SetVisible(TFALSE);
    if (m_pBase) {
        m_pBase->SetHash(0);
        m_pBase->SetVisible(TFALSE);
    }
}

void APropTurret::Turn(TFLOAT a_fDeltaTime)
{
    if (TVector4::VEC_ZERO.IsEqual(m_vDirection))
        return;
    static ACharEntity::TurnSettings s_oSettings = { 0.05f, g_fPi * 2.0f, 0.1f, 18.0f, 18.0f };
    TMatrix44 oMatrix = GetTransform();
    TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    TFLOAT fAngle = TMath::AngleBetweenXZ(vForward, m_vDirection);
    if (TMath::Abs(fAngle) > 0.08f && m_fTurnSpeed < s_oSettings.m_fMaxTurnSpeed)
        m_fTurnSpeed += s_oSettings.m_fAcceleration * a_fDeltaTime;
    else if (TMath::Abs(fAngle) <= 0.3f && m_fTurnSpeed > s_oSettings.m_fMinTurnSpeed)
        m_fTurnSpeed -= s_oSettings.m_fDeceleration * a_fDeltaTime;
    if (m_fTurnSpeed < s_oSettings.m_fMinTurnSpeed)
        m_fTurnSpeed = s_oSettings.m_fMinTurnSpeed;
    if (m_fTurnSpeed > s_oSettings.m_fMaxTurnSpeed)
        m_fTurnSpeed = s_oSettings.m_fMaxTurnSpeed;
    if (fAngle > s_oSettings.m_fMinAngle) {
        TFLOAT fTurn = g_fPi * m_fTurnSpeed * a_fDeltaTime;
        if (fTurn > fAngle)
            fTurn = fAngle;
        oMatrix.RotateY(fTurn);
        SetMatrix(oMatrix);
    } else if (fAngle < -s_oSettings.m_fMinAngle) {
        TFLOAT fTurn = -g_fPi * m_fTurnSpeed * a_fDeltaTime;
        if (fTurn < fAngle)
            fTurn = fAngle;
        oMatrix.RotateY(fTurn);
        SetMatrix(oMatrix);
    } else {
        m_fTurnSpeed = 0.0f;
    }
    PlayTurnAnimation(fAngle, s_oSettings);
}

void APropTurret::PlayTurnAnimation(TFLOAT a_fAngle, const ACharEntity::TurnSettings &a_rcSettings)
{
    TModelAnimInterface *pAnim = GetModelComponent()->m_pModelInstance->m_pAnimInterface;
    if (a_fAngle < 0.0f && a_fAngle < -a_rcSettings.m_fMinAngle) {
        if (!pAnim->GetAnimation(m_iTurnLeftAnim))
            pAnim->AddAnim(m_iTurnLeftAnim, 0.15f, 1.0f, 1.0f);
    } else if (a_fAngle > 0.0f && a_fAngle > a_rcSettings.m_fMinAngle) {
        if (!pAnim->GetAnimation(m_iTurnRightAnim))
            pAnim->AddAnim(m_iTurnRightAnim, 0.15f, 1.0f, 1.0f);
    } else {
        pAnim->StopAnim(m_iTurnLeftAnim, 0.15f);
        pAnim->StopAnim(m_iTurnRightAnim, 0.15f);
    }
}

void APropTurret::UpdateDirection()
{
    if (m_pTarget) {
        m_vDirection = m_vTarget - GetPosition();
        m_vDirection.NormaliseXZ();
    }
}

TFLOAT APropTurret::GetAnimationLength()
{
    return GetModelComponent()->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnims[m_iState]);
}

void APropTurret::SetVisible(TBOOL a_bVisible)
{
    if (m_iState == STATE_Hidden)
        a_bVisible = TFALSE;
    SetHash(a_bVisible);
    AProp::SetVisible(a_bVisible);
    if (m_pBase) {
        m_pBase->SetHash(a_bVisible);
        m_pBase->SetVisible(a_bVisible);
    }
    m_oShadow.SetVisible(a_bVisible);
}

void APropTurret::Reset()
{
    m_iState = STATE_Idle;
    m_vTarget = TVector4::VEC_ZERO;
    SetHash(1);
    SetVisible(TTRUE);
    GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(1.0f);
    if (m_pBase) {
        m_pBase->SetHash(1);
        m_pBase->SetVisible(TTRUE);
    }
}

TVector4 APropTurret::GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity)
{
    TVector4 vForce = a_pEntity->GetPosition() - GetPosition();
    vForce.NormaliseXZ();
    return vForce * 4.5f;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropTurret_Stripped() { return -1.0f; }
