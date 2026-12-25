// The sand that the sand monster breathes at the players.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEntityIOPacket.h"
#include "game/APlayerEntity.h"
#include "game/ASandMonster.h"
#include "game/AGndMotorComponent.h"
#include "game/ASandBreath.h"
#include "game/APlayerManager.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT g_fOnGroundTime;

// Projectiles.
TBOOL IsBlockedByShell(TINT a_iAttackType)
{
    switch (a_iAttackType) {
    case AAttackMessage::ATTACK_DannyBolt:
    case AAttackMessage::ATTACK_BobBubble:
    case AAttackMessage::ATTACK_BobBubbleStream:
    case AAttackMessage::ATTACK_SamPeeler:
    case AAttackMessage::ATTACK_SandyStar:
    case AAttackMessage::ATTACK_WandaStar:
    case AAttackMessage::ATTACK_SandGruntMissile:
    case AAttackMessage::ATTACK_CrustyBoomerang:
    case AAttackMessage::ATTACK_UnusedProjectile0:
    case AAttackMessage::ATTACK_UnusedProjectile1:
    case AAttackMessage::ATTACK_UnusedProjectile2:
    case AAttackMessage::ATTACK_VolcanicGruntMissile:
    case AAttackMessage::ATTACK_SeedPod:
    case AAttackMessage::ATTACK_VegieBruteSeedPod:
    case AAttackMessage::ATTACK_TurretMissile:
        return TTRUE;
    }
    return TFALSE;
}

ASandBreath::ASandBreath(ASandMonster *a_pOwner)
    : m_pOwner(a_pOwner), m_eState(STATE_None), m_oCatch(AAttackMessage::ATTACK_Catch, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0),
      m_oRelease(AAttackMessage::ATTACK_Release, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0)
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        m_aVictims[i].m_oPile.Initialize("FXC_SandPileBuildUp");
        m_aVictims[i].m_oShake.Initialize("Dbr_Small_SandOnly");
        m_aVictims[i].m_oFree.Initialize("Dbr_Small_Sand");
    }
}

ASandBreath::~ASandBreath() {}

void ASandBreath::Start()
{
    if (m_eState == STATE_None)
        m_eState = STATE_Starting;
}

void ASandBreath::BeginBreathing()
{
    if (m_eState == STATE_Starting) {
        m_eState = STATE_Breathing;
        TVector4 vPosition = m_pOwner->GetPosition();
        AEnemyBehaviour *pBehaviour = (AEnemyBehaviour *)m_pOwner->GetBehaviour();
        TVector4 vDirection;
        if (pBehaviour->GetSelectedEnemy()) {
            vDirection = pBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL) - vPosition;
            vDirection.NormaliseXZ();
        } else
            vDirection = m_pOwner->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
    }
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        m_aVictims[i].m_pPlayer = TNULL;
        m_aVictims[i].m_fTime = -1.0f;
        m_aVictims[i].m_fShakeTime = -1.0f;
    }
}

void ASandBreath::Stop()
{
    switch (m_eState) {
    case STATE_Starting:
    case STATE_Breathing:
        m_eState = STATE_Stopped;
        break;
    }
}

void ASandBreath::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_None:
    case STATE_Starting:
        break;
    case STATE_Breathing:
        m_vPosition = m_pOwner->GetPosition();
        CatchPlayers(m_vPosition + m_pOwner->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD), 0.5f);
        CatchPlayers(m_vPosition + m_pOwner->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD) * 2.0f, 1.0f);
        CatchPlayers(m_vPosition + m_pOwner->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD) * 2.0f * 2.0f, 1.5f);
        if (HasVictim() || IsEffectPlaying())
            UpdateVictims(a_fDeltaTime);
        break;
    case STATE_Stopped:
        if (HasVictim() || IsEffectPlaying())
            m_eState = STATE_Ending;
        else
            m_eState = STATE_None;
        break;
    case STATE_Ending:
        if (HasVictim() || IsEffectPlaying())
            UpdateVictims(a_fDeltaTime);
        else
            m_eState = STATE_None;
        break;
    }
}

void ASandBreath::CatchPlayers(const TVector4 &a_rcPosition, TFLOAT a_fRadius)
{
    APlayerEntity *apPlayers[4];
    APlayerManager::ms_pSingleton->GetCharacters(apPlayers);
    TFLOAT fRadiusSq = a_fRadius * a_fRadius;
    for (TINT i = 0; i < 4; i++) {
        if (apPlayers[i] && TVector4::DistanceSqXZ(apPlayers[i]->GetPosition(), a_rcPosition) < fRadiusSq && !IsVictim(apPlayers[i]) &&
            !apPlayers[i]->IsJumpState(apPlayers[i]->GetState()) && apPlayers[i]->GetMotor()->IsOnGround(g_fOnGroundTime) &&
            apPlayers[i]->GetMotor()->m_iState == 1) {
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &m_oCatch);
            apPlayers[i]->HandleEntityIO(m_pOwner, oPacket);
            Victim *pVictim = GetFreeVictim();
            if (pVictim) {
                pVictim->m_pPlayer = apPlayers[i];
                pVictim->m_fTime = m_pOwner->GetTrapTime();
                if (pVictim->m_oPile.IsFinished())
                    pVictim->m_oPile.TriggerEffect(pVictim->m_pPlayer->GetTransform());
            }
        }
    }
}

APlayerEntity *ASandBreath::GetClosestVictim(const TVector4 &a_rcPosition)
{
    APlayerEntity *pBest = TNULL;
    TFLOAT fBest = 3.4028235e38f;
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (m_aVictims[i].m_fTime > 0.0f && m_aVictims[i].m_pPlayer) {
            TFLOAT fDistance = TVector4::DistanceSq(m_aVictims[i].m_pPlayer->GetPosition(), a_rcPosition);
            if (fDistance < fBest) {
                pBest = m_aVictims[i].m_pPlayer;
                fBest = fDistance;
            }
        }
    }
    return pBest;
}

TBOOL ASandBreath::HasVictim()
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (m_aVictims[i].m_fTime > 0.0f)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandBreath::IsEffectPlaying()
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (!m_aVictims[i].m_oPile.IsFinished() || !m_aVictims[i].m_oShake.IsFinished() || !m_aVictims[i].m_oFree.IsFinished())
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandBreath::IsVictim(APlayerEntity *a_pPlayer)
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (m_aVictims[i].m_pPlayer == a_pPlayer)
            return TTRUE;
    }
    return TFALSE;
}

void ASandBreath::UpdateVictims(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        Victim &rVictim = m_aVictims[i];
        if (rVictim.m_fTime > 0.0f) {
            if (rVictim.m_fShakeTime > 0.0f)
                rVictim.m_fShakeTime -= a_fDeltaTime;
            else if (rVictim.m_pPlayer->IsStruggling()) {
                if (rVictim.m_oShake.IsFinished()) {
                    TMatrix44 oTransform = rVictim.m_pPlayer->GetTransform();
                    oTransform.Translate(0.0f, -0.5f, 0.0f);
                    rVictim.m_oShake.TriggerEffect(oTransform);
                }
                rVictim.m_fTime -= m_pOwner->GetShakeOffTime();
                rVictim.m_fShakeTime = m_pOwner->GetShakeDelay();
            }
            rVictim.m_fTime -= a_fDeltaTime;
            if (rVictim.m_fTime <= 0.0f || !rVictim.m_pPlayer->IsTrapped()) {
                rVictim.m_fTime = -1.0f;
                TMatrix44 oTransform = rVictim.m_pPlayer->GetTransform();
                oTransform.Translate(0.0f, -0.5f, 0.0f);
                rVictim.m_oFree.TriggerEffect(oTransform);
                rVictim.m_oPile.StopInstant();
                Release(rVictim);
            }
        }
        rVictim.m_oPile.Update(a_fDeltaTime);
        rVictim.m_oShake.Update(a_fDeltaTime);
        rVictim.m_oFree.Update(a_fDeltaTime);
    }
}

void ASandBreath::Release(Victim &a_rVictim)
{
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &m_oRelease);
    a_rVictim.m_pPlayer->HandleEntityIO(m_pOwner, oPacket);
}

ASandBreath::Victim *ASandBreath::GetFreeVictim()
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (!m_aVictims[i].m_pPlayer)
            return &m_aVictims[i];
    }
    return TNULL;
}

TBOOL ASandBreath::IsActive()
{
    TBOOL bActive = TFALSE;
    if (m_eState != STATE_None || HasVictim() || IsEffectPlaying())
        bActive = TTRUE;
    return bActive;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandBreath_Stripped()
{
    return -1.0f;
}
