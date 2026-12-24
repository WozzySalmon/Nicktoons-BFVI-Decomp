// The sand that the sand monster breathes at the players.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEntityIOPacket.h"
#include "game/APlayerEntity.h"
#include "game/ASandMonster.h"
#include "game/AGndMotorComponent.h"
#include "game/TUnk7F163804.h"
#include "game/TUnk8013558C.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT lbl_80136B44 __asm__("lbl_80136B44");

// Which of some numbers these are is unknown.
TBOOL Unk7F163754(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 2:
    case 4:
    case 5:
    case 9:
    case 11:
    case 13:
    case 19:
    case 24:
    case 25:
    case 28:
    case 32:
    case 35:
    case 37:
    case 41:
    case 43:
        return TTRUE;
    }
    return TFALSE;
}

TUnk7F163804::TUnk7F163804(ASandMonster *a_pOwner)
    : m_pOwner(a_pOwner), m_eState(STATE_None), m_oCatch(21, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0),
      m_oRelease(22, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0)
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        m_aVictims[i].m_oPile.Initialize("FXC_SandPileBuildUp");
        m_aVictims[i].m_oShake.Initialize("Dbr_Small_SandOnly");
        m_aVictims[i].m_oFree.Initialize("Dbr_Small_Sand");
    }
}

TUnk7F163804::~TUnk7F163804() {}

void TUnk7F163804::Unk7F1639E0()
{
    if (m_eState == STATE_None)
        m_eState = STATE_Starting;
}

void TUnk7F163804::Unk7F1639F8()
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

void TUnk7F163804::Unk7F163B80()
{
    switch (m_eState) {
    case STATE_Starting:
    case STATE_Breathing:
        m_eState = STATE_Stopped;
        break;
    }
}

void TUnk7F163804::Unk7F163BA0(TFLOAT a_fDeltaTime)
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
        if (Unk7F1640E8() || IsEffectPlaying())
            UpdateVictims(a_fDeltaTime);
        break;
    case STATE_Stopped:
        if (Unk7F1640E8() || IsEffectPlaying())
            m_eState = STATE_Ending;
        else
            m_eState = STATE_None;
        break;
    case STATE_Ending:
        if (Unk7F1640E8() || IsEffectPlaying())
            UpdateVictims(a_fDeltaTime);
        else
            m_eState = STATE_None;
        break;
    }
}

void TUnk7F163804::CatchPlayers(const TVector4 &a_rcPosition, TFLOAT a_fRadius)
{
    APlayerEntity *apPlayers[4];
    lbl_8013558C->Unk7F10E480(apPlayers);
    TFLOAT fRadiusSq = a_fRadius * a_fRadius;
    for (TINT i = 0; i < 4; i++) {
        if (apPlayers[i] && TVector4::DistanceSqXZ(apPlayers[i]->GetPosition(), a_rcPosition) < fRadiusSq && !IsVictim(apPlayers[i]) &&
            !apPlayers[i]->IsJumpState(apPlayers[i]->GetState()) && apPlayers[i]->GetMotor()->IsOnGround(lbl_80136B44) &&
            apPlayers[i]->GetMotor()->m_iState == 1) {
            AEntityIOPacket oPacket(6, &m_oCatch);
            apPlayers[i]->HandleEntityIO(m_pOwner, oPacket);
            Victim *pVictim = GetFreeVictim();
            if (pVictim) {
                pVictim->m_pPlayer = apPlayers[i];
                pVictim->m_fTime = m_pOwner->GetUnkB4();
                if (pVictim->m_oPile.IsFinished())
                    pVictim->m_oPile.TriggerEffect(pVictim->m_pPlayer->GetTransform());
            }
        }
    }
}

APlayerEntity *TUnk7F163804::Unk7F164048(const TVector4 &a_rcPosition)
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

TBOOL TUnk7F163804::Unk7F1640E8()
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (m_aVictims[i].m_fTime > 0.0f)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F163804::IsEffectPlaying()
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (!m_aVictims[i].m_oPile.IsFinished() || !m_aVictims[i].m_oShake.IsFinished() || !m_aVictims[i].m_oFree.IsFinished())
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F163804::IsVictim(APlayerEntity *a_pPlayer)
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (m_aVictims[i].m_pPlayer == a_pPlayer)
            return TTRUE;
    }
    return TFALSE;
}

void TUnk7F163804::UpdateVictims(TFLOAT a_fDeltaTime)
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
                rVictim.m_fTime -= m_pOwner->GetUnkB8();
                rVictim.m_fShakeTime = m_pOwner->GetUnkBC();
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

void TUnk7F163804::Release(Victim &a_rVictim)
{
    AEntityIOPacket oPacket(6, &m_oRelease);
    a_rVictim.m_pPlayer->HandleEntityIO(m_pOwner, oPacket);
}

TUnk7F163804::Victim *TUnk7F163804::GetFreeVictim()
{
    for (TINT i = 0; i < MAX_VICTIMS; i++) {
        if (!m_aVictims[i].m_pPlayer)
            return &m_aVictims[i];
    }
    return TNULL;
}

TBOOL TUnk7F163804::Unk7F164524()
{
    TBOOL bActive = TFALSE;
    if (m_eState != STATE_None || Unk7F1640E8() || IsEffectPlaying())
        bActive = TTRUE;
    return bActive;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F163804_Stripped()
{
    return -1.0f;
}
