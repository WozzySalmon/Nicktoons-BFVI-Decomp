// Unit 0x7F0FEF50-0x7F10C694: APlayerEntity (include/game/APlayerEntity.h).
#ifndef JUMP_FACTOR
#define JUMP_FACTOR 1.6f
#endif
#include <new>
#include "toshi/TTextureNames.h"
#include "game/APickupTypes.h"
#include "game/AAIHint.h"
#include "game/AAINavigator.h"
#include "game/AAINetwork.h"
#include "game/AAINode.h"
#include "game/AAttackMessage.h"
#include "game/ABaseEntity.h"
#include "game/ACamera.h"
#include "game/ACollisionFunctor.h"
#include "game/AConsoleVar.h"
#include "game/AEnemy.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APathfindingComponent.h"
#include "game/APickupDamageBoost.h"
#include "game/APickupManager.h"
#include "game/APickupSpeedBoost.h"
#include "game/APickupableComponent.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/APlayerInlines.h"
#include "game/APlayerSchedule.h"
#include "game/APropCatapult.h"
#include "game/APropClimbable.h"
#include "game/APropCrustyShell.h"
#include "game/ARandom.h"
#include "game/SoundFunctions.h"
#include "game/AVibrationManager.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/AGameEventManager.h"
#include "game/ACharacterEffects.h"
#include "game/AGndMotorComponent.h"
#include "game/ASandBreath.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "game/AEntityHash.h"
#include "game/APlayerManager.h"
#include "toshi/TMath.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TPlane.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TCollision.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"

// sinf under another name: GCC knows `sinf` itself, as a function that reads no memory,
// and the original's code reads ms_pData again after the call.
extern "C" TFLOAT Sine(TFLOAT a_fValue) __asm__("sinf");


void AddLevelLoss();
TBOOL IsBlockedByShell(TINT a_iType);

ACharEntity::TurnSettings APlayerEntity::ms_oTurnSettings;
ACharEntity::TurnSettings APlayerEntity::ms_oAttackTurnSettings;
ACharEntity::TurnSettings APlayerEntity::ms_oFloatTurnSettings;

TTRB *APlayerEntity::ms_pPlayerTRB = TNULL;
APlayerSettings *APlayerEntity::ms_pData = TNULL;

// Heights above the ground (seconds of falling): close to it, and landed.
extern const TFLOAT g_fNearGround = 0.3f;
extern const TFLOAT g_fUnusedPlayer0 = 0.3f;
extern const TFLOAT g_fUnusedPlayer1 = 0.3f;
extern const TFLOAT g_fUnusedPlayer2 = 0.03f;
extern const TFLOAT g_fLanded = 0.04f;

// Doesn't hit what can be climbed.
class ANotClimbableFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
};

// Finds ground that isn't too steep to stand on.
class AGroundFunctor : public ACollisionFunctor {
public:
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
};

// What it can attack.
class ATargetFilter : public AEntityHashFilter {
public:
    virtual TBOOL Accept(ABaseEntity *a_pEntity);
};

// What it can use.
class AUsableFilter : public AEntityHashFilter {
public:
    virtual TBOOL Accept(ABaseEntity *a_pEntity);
};

// What it can change to: another player character.
class APlayerFilter : public AEntityHashFilter {
public:
    APlayerFilter(ABaseEntity *a_pSelf) : m_pSelf(a_pSelf) {}
    virtual TBOOL Accept(ABaseEntity *a_pEntity);

    ABaseEntity *m_pSelf; // 0x4
};

// Turns between the axes of the models' bones.
static const TMatrix44 s_oRotateX90(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oRotateY180(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oRotateX270(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oRotateY180X270(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ACharEntity, 0x0, 1);

// The console variables of the players. Only the last two do something.
static AConsoleVar s_cvShowState("player_show_state", false);
static AConsoleVar s_cvShowTargetting("player_show_targetting", false);
static AConsoleVar s_cvShowInteraction("player_show_interaction", false);
static AConsoleVar s_cvShowVelocity("player_show_velocity", false);
static AConsoleVar s_cvShowJumping("player_show_jumping", false);
static AConsoleVar s_cvUnlimitedChaining("player_unlimited_chaining", false);
static AConsoleVar s_cvSpeedBoost("player_speed_boost", 1.0f);

// Inline helpers of this file.

// The side of a plane that a point is on: 1, -1 or 0.
static inline TFLOAT GetSide(const TPlane &a_rcPlane, const TVector4 &a_rcPoint)
{
    TFLOAT fDistance = a_rcPlane.GetDistance(a_rcPoint);
    if (fDistance > 0.0f)
        return 1.0f;
    if (fDistance < 0.0f)
        return -1.0f;
    return 0.0f;
}

// Carries a shell and can use it.
static inline TBOOL IsShellState(const APlayerEntity::States *a_pStates, TINT a_iState)
{
    if (a_pStates->m_iShellReady == a_iState || a_pStates->m_iShellIdle == a_iState || a_pStates->m_iShellRun == a_iState ||
        a_pStates->m_iShellThrow == a_iState)
        return TTRUE;
    return TFALSE;
}

// The same with picking it up and letting go of it.
static inline TBOOL IsAnyShellState(const APlayerEntity::States *a_pStates, TINT a_iState)
{
    if (a_pStates->m_iShellPickUp == a_iState || a_pStates->m_iShellReady == a_iState || a_pStates->m_iShellIdle == a_iState ||
        a_pStates->m_iShellRun == a_iState || a_pStates->m_iShellThrow == a_iState || a_pStates->m_iShellDrop == a_iState)
        return TTRUE;
    return TFALSE;
}

APlayerEntity::APlayerEntity()
    : m_fStateLength(0.0f), m_uiButtons(0), m_pShell(TNULL), m_oShadow(0, 0.7f), m_pEntry(TNULL), m_pTarget(TNULL), m_pUsable(TNULL),
      m_uiPlayerFlags(0), m_iAttackState(-1), m_fFallTime(0.0f), m_vClimbNormal(TVector4::VEC_POSX), m_pClimbable(TNULL),
      m_vRespawnPoint(TVector4::VEC_ZERO), m_bInDeathZone(TFALSE), m_uiZoneFlags(0), m_bTrapped(TFALSE), m_fRunTime(0.0f), m_iHandNode(-1),
      m_iShellNode(-1), m_vTilt(TVector2::VEC_ZERO), m_fBobTime(0.0f), m_fLostTime(0.0f), m_fTeleportDelay(0.0f), m_fTrapTime(0.0f),
      m_bMoved(TFALSE), m_fBounceSpeed(0.0f), m_vLastStick(TVector2::VEC_ZERO), m_vStartPosition(TVector4::VEC_ZERO)
{
    AddFlags(AEntityFlags::FLAG_Player);
    AddFlags(AEntityFlags::FLAG_AlwaysUpdate);
    m_fFidgetTime = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(ms_pData->m_fMinFidgetTime, ms_pData->m_fMaxFidgetTime);
    m_oTrapFX.Initialize("FXC_FuriousFlora_Trap");
    m_oSmallLeavesFX.Initialize("Dbr_Small_Leaf");
    m_oLargeLeavesFX.Initialize("Dbr_Large_Leaf");
}

APlayerEntity::~APlayerEntity() {}

void APlayerEntity::InitialiseStatic()
{
    TString8 strFile("data/entities/Players/data.trb");
    ms_pPlayerTRB = new TTRB;
    if (ms_pPlayerTRB->Load(strFile.GetBuffer(), 0) != TTRB::ERROR_OK) {
        delete ms_pPlayerTRB;
        ms_pPlayerTRB = TNULL;
        return;
    }
    ms_pData = (APlayerSettings *)ms_pPlayerTRB->GetSymbolAddress("Main");
    ms_oAttackTurnSettings.m_fMinAngle = ms_pData->m_oAttackTurn.m_fMinAngle;
    ms_oAttackTurnSettings.m_fMaxTurnSpeed = ms_pData->m_oAttackTurn.m_fMaxTurnSpeed;
    ms_oAttackTurnSettings.m_fMinTurnSpeed = ms_pData->m_oAttackTurn.m_fMinTurnSpeed;
    ms_oAttackTurnSettings.m_fAcceleration = ms_pData->m_oAttackTurn.m_fAcceleration;
    ms_oAttackTurnSettings.m_fDeceleration = ms_pData->m_oAttackTurn.m_fDeceleration;
    ms_oTurnSettings.m_fMinAngle = ms_pData->m_oTurn.m_fMinAngle;
    ms_oTurnSettings.m_fMaxTurnSpeed = ms_pData->m_oTurn.m_fMaxTurnSpeed;
    ms_oTurnSettings.m_fMinTurnSpeed = ms_pData->m_oTurn.m_fMinTurnSpeed;
    ms_oTurnSettings.m_fAcceleration = ms_pData->m_oTurn.m_fAcceleration;
    ms_oTurnSettings.m_fDeceleration = ms_pData->m_oTurn.m_fDeceleration;
    ms_oFloatTurnSettings.m_fMinAngle = ms_pData->m_oWindTurn.m_fMinAngle;
    ms_oFloatTurnSettings.m_fMaxTurnSpeed = ms_pData->m_oWindTurn.m_fMaxTurnSpeed;
    ms_oFloatTurnSettings.m_fMinTurnSpeed = ms_pData->m_oWindTurn.m_fMinTurnSpeed;
    ms_oFloatTurnSettings.m_fAcceleration = ms_pData->m_oWindTurn.m_fAcceleration;
    ms_oFloatTurnSettings.m_fDeceleration = ms_pData->m_oWindTurn.m_fDeceleration;
}

void APlayerEntity::DeinitialiseStatic()
{
    ms_pData = TNULL;
    delete ms_pPlayerTRB;
    ms_pPlayerTRB = TNULL;
}

void APlayerEntity::OnDataLoad()
{
    GetMotor()->m_fTerminalVelocity = ms_pData->m_fMaxFallSpeed;
    GetPathfinding()->m_fJumpSpeed = ms_pData->m_fJumpSpeed;
    GetPathfinding();
}

void APlayerEntity::PostCreate()
{
    TVector4 vHalfSize(0.15f, 0.65f, 0.15f);
    m_fEntityRadius = vHalfSize.Magnitude();
    GetCollisionObject()->SetHalfSize(vHalfSize);
    SetBBox(vHalfSize);
    m_vRespawnPoint = GetPosition();
    m_vStartPosition = GetPosition();
}

void APlayerEntity::Create()
{
    ACharEntity::Create();
    SetCanJump(TTRUE);
    SetCanDoubleJump(TTRUE);
    SetUseNetwork(TTRUE);
    GetPathfinding()->SetFlag(0x80);
    GetPathfinding()->SetFlag(0x20);
    SetState(GetStates()->m_iIdle);
    GetPathfinding()->m_bEnabled = TTRUE;
    GetBehaviour()->m_bEnabled = TTRUE;
    GetSchedule()->m_bEnabled = TTRUE;
    m_iCollisionMask = CollisionMask_Allies;
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
}

const ACharEntity::TurnSettings *APlayerEntity::GetTurnSettings()
{
    if (IsAttackState(m_iEntityState) == TTRUE)
        return &ms_oAttackTurnSettings;
    if (IsFloatState(m_iEntityState))
        return &ms_oFloatTurnSettings;
    return &ms_oTurnSettings;
}

void APlayerEntity::SetPlayer(APlayer *a_pEntry, TBOOL a_bEndSuit)
{
    m_pEntry = a_pEntry;
    m_pTarget = TNULL;
    if (!a_pEntry) {
        m_bHuman = TFALSE;
        m_uiButtons = 0;
        GetPathfinding()->m_bEnabled = TTRUE;
        GetPathfinding()->ResetComponent();
        GetBehaviour()->m_bEnabled = TTRUE;
        GetBehaviour()->ResetComponent();
        GetSchedule()->m_bEnabled = TTRUE;
        GetSchedule()->ResetComponent();
        m_iCollisionMask = CollisionMask_Allies;
    } else {
        m_bHuman = TTRUE;
        m_eCurrentTask = TASK_Invalid;
        GetPathfinding()->m_bEnabled = TFALSE;
        GetBehaviour()->ResetComponent();
        GetBehaviour()->m_bEnabled = TFALSE;
        GetSchedule()->ResetComponent();
        GetSchedule()->m_bEnabled = TFALSE;
        m_iCollisionMask = CollisionMask_Players;
        StopMoved();
        SetState(GetMoveState());
        m_uiButtons |= BUTTON_Swap;
    }
    if (!a_pEntry)
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_AI;
    else
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AI;
}

void APlayerEntity::SetForced(TINT a_eForced)
{
    if (a_eForced != APlayerBehaviour::FORCED_None) {
        APlayer *pEntry = m_pEntry;
        SetPlayer(TNULL, TFALSE);
        m_pEntry = pEntry;
        ((APlayerBehaviour *)GetBehaviour())->SetForcedSchedule(a_eForced);
        return;
    }
    if (!m_bHuman && m_pEntry)
        SetPlayer(m_pEntry, TFALSE);
}

// a_rOut = -a_rcVec, with its w (which changes nothing for a vector and
// itself, but it takes a register for a while).
static inline void Negate(TVector4 &a_rOut, const TVector4 &a_rcVec)
{
    a_rOut.x = -a_rcVec.x;
    a_rOut.y = -a_rcVec.y;
    a_rOut.z = -a_rcVec.z;
    a_rOut.w = a_rcVec.w;
}

void APlayerEntity::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_PlayerAttack:
        if (m_bHuman && IsCatapultState(m_iEntityState))
            break;
    case AEntityIOPacket::MESSAGE_EnemyAttack:
    case AEntityIOPacket::MESSAGE_PropAttack: {
        if (!m_bHuman && DoesAIBlock())
            break;
        AAttackMessage *pMessage = (AAttackMessage *)a_rcPacket.m_pData;
        if (CanBeHit(pMessage->m_eType) != TTRUE)
            break;
        if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EnemyAttack && IsInCatapult())
            ((APropCatapult *)m_pUsable)->Release();
        if (!pMessage->m_vDirection.IsNormalised(0.05f)) {
            pMessage->m_vDirection = GetPosition() - pMessage->m_vPosition;
            pMessage->m_vDirection.NormaliseXZ();
        }
        TINT iRecoil;
        if (GetMotor()->IsOnGround(g_fOnGroundTime) == TTRUE) {
            iRecoil = pMessage->m_iRecoil;
            m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        } else {
            iRecoil = RECOIL_KnockUp;
            if (CanDoubleJump())
                m_uiPlayerFlags |= FLAG_CanDoubleJump;
            else
                m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        }
        if (pMessage->m_eType == AAttackMessage::ATTACK_Catch) {
            SetTrapped(TTRUE);
        } else if (pMessage->m_eType == AAttackMessage::ATTACK_Release) {
            SetTrapped(TFALSE);
        } else if (pMessage->m_eType == AAttackMessage::ATTACK_SeedPod && GetMotor()->IsOnGround(g_fOnGroundTime)) {
            m_fTrapTime = pMessage->m_vDirection.x;
            SetTrapped(TTRUE);
        } else {
            SetTrapped(TFALSE);
            if (m_bHuman == TTRUE)
                ApplyRecoil(iRecoil, pMessage->m_vDirection);
        }
        TINT iDamage = 2;
        if (pMessage->m_eType != AAttackMessage::ATTACK_ThrownShell)
            iDamage = pMessage->m_iDamage;
        if (m_bHuman == TTRUE && a_rcPacket.m_iMessage != AEntityIOPacket::MESSAGE_PlayerAttack)
            m_pEntry->TakeDamage(iDamage);
        break;
    }
    case AEntityIOPacket::MESSAGE_TrapAttack: {
        if (!m_bHuman && DoesAIBlock())
            break;
        ASimpleAttackMessage *pHit = (ASimpleAttackMessage *)a_rcPacket.m_pData;
        if (CanBeHit(AAttackMessage::ATTACK_SeedPod) != TTRUE)
            break;
        if (!pHit->m_vDirection.IsNormalised(0.05f)) {
            pHit->m_vDirection = GetPosition() - pHit->m_vPosition;
            pHit->m_vDirection.NormaliseXZ();
        }
        if (m_pShell) {
            APickupableComponent::ThrowData oData(TFALSE, TVector4::VEC_ZERO);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Throw, &oData);
            m_pShell->HandleEntityIO(this, oPacket);
            m_pShell = TNULL;
        }
        TINT iRecoil;
        if (GetMotor()->IsOnGround(g_fOnGroundTime) == TTRUE) {
            iRecoil = pHit->m_iRecoil;
            m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        } else {
            iRecoil = RECOIL_KnockUp;
            if (CanDoubleJump())
                m_uiPlayerFlags |= FLAG_CanDoubleJump;
            else
                m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        }
        if (GetMotor()->IsOnGround(g_fOnGroundTime)) {
            SetTrapped(TTRUE, pHit->m_fTrapTime);
        } else {
            SetTrapped(TFALSE);
            if (m_bHuman == TTRUE)
                ApplyRecoil(iRecoil, pHit->m_vDirection);
        }
        if (m_bHuman == TTRUE)
            m_pEntry->TakeDamage(pHit->m_iDamage);
        break;
    }
    case AEntityIOPacket::MESSAGE_Bounce:
        m_uiPlayerFlags |= FLAG_Bounced;
        if (CanBounce()) {
            if (GetMotor()->m_fCurrentSpeed > g_fMinSpeed)
                SetState(GetStates()->m_iRunBounce);
            else
                SetState(GetStates()->m_iBounce);
        }
        break;
    case AEntityIOPacket::MESSAGE_WalkZone:
        m_uiZoneFlags |= ZONEFLAG_Walk;
        break;
    case AEntityIOPacket::MESSAGE_NoJumpZone:
        m_uiZoneFlags |= ZONEFLAG_NoJump;
        break;
    case AEntityIOPacket::MESSAGE_Catapult:
        switch (*(TINT *)a_rcPacket.m_pData) {
        case APropCatapult::USE_Fire:
            SetState(GetStates()->m_iCatapultFire);
            break;
        case APropCatapult::USE_Enter:
            SetState(GetStates()->m_iCatapult);
            break;
        case APropCatapult::USE_Leave: {
            TVector4 vPosition = (const TVector4 &)GetTransform().m_f31;
            vPosition.w = 1.0f;
            vPosition.NormaliseXZ();
            Negate(vPosition, vPosition);
            vPosition += GetPosition();
            FindFreePosition(vPosition);
            SetPosition(vPosition);
            SetState(GetStates()->m_iIdle);
            break;
        }
        }
        break;
    case AEntityIOPacket::MESSAGE_PullLever:
        if (m_bHuman) {
            SetForced(APlayerBehaviour::FORCED_InteractLever);
            ((APlayerBehaviour *)GetBehaviour())->SetHintPlace(((const TVector4 *)a_rcPacket.m_pData)[0], ((const TVector4 *)a_rcPacket.m_pData)[1]);
        }
        break;
    case AEntityIOPacket::MESSAGE_Kill: {
        m_uiPlayerFlags |= FLAG_NoRespawnPoint;
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        if (pPlayers->GetPlayerAt(pPlayers->m_iMainPlayer)->m_pPlayer == this && pPlayers->m_oPlayers.Size() == 2)
            pPlayers->SwapPlayers();
        break;
    }
    case AEntityIOPacket::MESSAGE_Quicksand:
        m_uiPlayerFlags |= FLAG_InQuicksand;
        break;
    case AEntityIOPacket::MESSAGE_Unbalance:
        m_uiPlayerFlags |= FLAG_Balancing;
        break;
    case AEntityIOPacket::MESSAGE_Wind:
        if (*(TINT *)a_rcPacket.m_pData)
            m_uiPlayerFlags |= FLAG_InBobbingWind;
        else
            m_uiPlayerFlags |= FLAG_InWind;
        break;
    case AEntityIOPacket::MESSAGE_Collect: {
        const TINT *piPickup = (const TINT *)a_rcPacket.m_pData;
        TINT iType = piPickup[0];
        switch (iType) {
        case PICKUPTYPE_Health:
            ACharacterEffects::ms_pSingleton->PlayEffect(this, 1);
            if (m_pEntry)
                m_pEntry->AddHealth(piPickup[1]);
            break;
        case PICKUPTYPE_Ammo:
            ACharacterEffects::ms_pSingleton->PlayEffect(this, 0);
            if (m_pEntry)
                m_pEntry->AddEnergy(piPickup[1]);
            break;
        case PICKUPTYPE_SpeedBoost: {
            TFLOAT fTime = piPickup[1];
            TFLOAT fRest = fTime - (TFLOAT)((APickupSpeedBoost *)a_pCaller)->GetFadeTime();
            m_pEntry->StartSpeedBoost(fTime, fRest, ((APickupSpeedBoost *)a_pCaller)->GetFactor());
            break;
        }
        case PICKUPTYPE_DamageBoost: {
            TFLOAT fTime = piPickup[1];
            m_pEntry->StartDamageBoost(fTime, ((APickupDamageBoost *)a_pCaller)->GetFactor());
            break;
        }
        case PICKUPTYPE_Invulnerability:
            m_pEntry->StartInvulnerability(piPickup[1]);
            break;
        }
        TINT iCount = piPickup[1];
        APickupManager::ms_pSingleton->AddPickups(iType, APlayerManager::ms_pSingleton->GetPlayerIndex(this), iCount);
        break;
    }
    case AEntityIOPacket::MESSAGE_PickedUp: {
        m_pShell = a_pCaller;
        m_iShellNode = a_pCaller->GetModelComponent()->m_pModelInstance->GetNode("ch_shelllocator");
        SetState(GetStates()->m_iShellPickUp);
        TVector4 vDirection = m_pShell->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        GetMotor()->SetFacing(vDirection);
        break;
    }
    case AEntityIOPacket::MESSAGE_Drop: {
        APickupableComponent::ThrowData oData(TFALSE, TVector4::VEC_ZERO);
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Drop, &oData);
        m_pShell->HandleEntityIO(this, oPacket);
        m_pShell = TNULL;
        SetState(GetStates()->m_iShellDrop);
        break;
    }
    case AEntityIOPacket::MESSAGE_FoundDecoration:
        if (m_bHuman == TTRUE && CanUse() == TTRUE) {
            SetForced(APlayerBehaviour::FORCED_Celebrate);
            TVector4 vDirection = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation() - GetPosition();
            vDirection.NormaliseXZ();
            GetMotor()->SetFacing(vDirection);
        }
        break;
    }
    ACharEntity::HandleEntityIO(a_pCaller, a_rcPacket);
}

TBOOL APlayerEntity::CanBeHit(TINT a_iType)
{
    TINT iState = m_iEntityState;
    if (IsRecoilState(iState) == TTRUE || IsDeadState(iState) == TTRUE)
        return TFALSE;
    iState = m_iEntityState;
    if (IsShellState(GetStates(), iState) && m_pShell->IsA(&APropCrustyShell::ms_oClass) && IsBlockedByShell(a_iType))
        return TFALSE;
    return TTRUE;
}

void APlayerEntity::OnEnterState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (a_iState == pStates->m_iJump || a_iState == pStates->m_iRunJump) {
        TVector4 vVelocity = GetMotor()->GetVelocity();
        if (HasPlayerFlag(FLAG_Bounced))
            vVelocity.y = -ms_pData->m_fJumpSpeed * JUMP_FACTOR - 4.0f;
        else
            vVelocity.y = m_fBounceSpeed - ms_pData->m_fJumpSpeed * JUMP_FACTOR;
        GetMotor()->SetVelocity(vVelocity);
    } else if (a_iState == pStates->m_iDoubleJump || a_iState == pStates->m_iRunDoubleJump) {
        TVector4 vVelocity = GetMotor()->GetVelocity();
        vVelocity.y = -ms_pData->m_fDoubleJumpSpeed * JUMP_FACTOR;
        GetMotor()->SetVelocity(vVelocity);
    } else if (a_iState == pStates->m_iBounce || a_iState == pStates->m_iRunBounce) {
        GetMotor()->Launch(TVector4(0.0f, -13.0f, 0.0f), 0.0f, 0.0f, TFALSE);
    } else if (a_iState == pStates->m_iCatapult || a_iState == pStates->m_iCatapultFire) {
        m_pMotor->m_bEnabled = TFALSE;
        m_pMotor->SetVelocity(TVector4::VEC_ZERO);
    } else if (IsClimbState(a_iState) == TTRUE) {
        GetMotor()->m_uiFlags |= 8;
        GetMotor()->m_fSpeed = ms_pData->m_fClimbSpeed * GetSpeedFactor();
        GetMotor()->SetCustomGravity(0.0f);
        GetMotor()->SetCustomTraction(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
        GetMotor()->SetCustomFriction(TVector4(200.0f, 200.0f, 200.0f, 1.0f));
        SetClimbing(TTRUE);
    } else if (a_iState == pStates->m_iPound) {
        GetMotor()->SetCustomGravity(0.0f);
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        GetMotor()->SetAcceleration(TVector4::VEC_ZERO);
    } else if (a_iState == pStates->m_iPoundFall) {
        GetMotor()->m_fTerminalVelocity = ms_pData->m_fPoundMaxFallSpeed;
        GetMotor()->SetCustomGravity(ms_pData->m_fPoundGravity);
    } else if (a_iState == pStates->m_iPoundLand) {
        Attack(0.0f, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_Pound, -1.0f, ms_pData->m_fPoundRange, 0.2f, 0, ms_pData->m_iPoundRecoil);
        ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, ms_pData->m_fPoundShake, ms_pData->m_fPoundShakeTime);
        Vibrate(8);
    } else if (IsFloatState(a_iState) == TTRUE) {
        GetMotor()->SetCustomFriction(*ms_pData->m_pvWindFriction);
        GetMotor()->SetCustomTraction(*ms_pData->m_pvWindTraction);
        m_vTilt = TVector2::VEC_ZERO;
        m_fBobTime = 0.0f;
    } else if (a_iState == pStates->m_iVibrate) {
        Vibrate(4);
    } else if (a_iState == pStates->m_iBounce || a_iState == pStates->m_iBounceFall || a_iState == pStates->m_iRunBounce ||
               a_iState == pStates->m_iRunBounceFall) {
        m_fBounceSpeed = 2.0f;
    } else if (a_iState == pStates->m_iDead) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        if (pPlayers->m_oPlayers.Size() > 1 && pPlayers->GetPlayerAt(pPlayers->m_iMainPlayer) == m_pEntry)
            pPlayers->SwapPlayers();
    }
    if (m_pShell && !IsAnyShellState(GetStates(), a_iState)) {
        APickupableComponent::ThrowData oData(TFALSE, TVector4::VEC_ZERO);
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Throw, &oData);
        m_pShell->HandleEntityIO(this, oPacket);
        m_pShell = TNULL;
    }
}

void APlayerEntity::OnLeaveState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (a_iState == pStates->m_iCatapult || a_iState == pStates->m_iCatapultFire) {
        m_pMotor->m_bEnabled = TTRUE;
    } else if (IsClimbState(a_iState) == TTRUE) {
        GetMotor()->m_fSpeed = ms_pData->m_fRunSpeed * GetSpeedFactor();
        GetMotor()->m_uiFlags &= ~1;
        GetMotor()->m_uiFlags &= ~2;
        GetMotor()->m_uiFlags &= ~4;
        GetMotor()->m_uiFlags &= ~8;
        SetClimbing(TFALSE);
    } else if (a_iState == pStates->m_iPound) {
        GetMotor()->m_uiFlags &= ~1;
    } else if (a_iState == pStates->m_iPoundFall) {
        GetMotor()->m_uiFlags &= ~1;
        GetMotor()->m_fTerminalVelocity = ms_pData->m_fMaxFallSpeed;
    } else if (IsAttackState(m_iEntityState) == TTRUE && m_pTarget) {
        TVector4 vDirection = m_pTarget->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        if (TVector4::DotProduct3(vDirection, GetMotor()->m_vFacing) > ms_pData->m_fTargetMinDot)
            GetMotor()->SetFacing(vDirection);
    } else if (a_iState == pStates->m_iRunStop) {
        m_fRunTime = 0.0f;
    } else if (IsFloatState(a_iState) == TTRUE) {
        GetMotor()->m_uiFlags &= ~4;
        GetMotor()->m_uiFlags &= ~2;
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Moved;
    } else if (a_iState == pStates->m_iBounce || a_iState == pStates->m_iBounceFall || a_iState == pStates->m_iRunBounce ||
               a_iState == pStates->m_iRunBounceFall) {
        m_fBounceSpeed = 0.0f;
    }
}

// MOD: writes the height of each jump to the log.
extern "C" void OSReport(const TCHAR *a_szFormat, ...);

static void ReportJump(APlayerEntity *a_pPlayer)
{
    static TFLOAT s_fGround = 0.0f;
    static TFLOAT s_fTop = 0.0f;
    static TINT s_iNumJumps = 0;
    TFLOAT fHeight = -a_pPlayer->GetPosition().y;
    if (a_pPlayer->GetMotor()->IsOnGround(0.05f)) {
        if (s_fTop - s_fGround > 0.3f)
            OSReport("MOD: jump %d was %d cm high\n", ++s_iNumJumps, (TINT)((s_fTop - s_fGround) * 100.0f));
        s_fGround = fHeight;
        s_fTop = fHeight;
    } else if (fHeight > s_fTop) {
        s_fTop = fHeight;
    }
}

void APlayerEntity::Tick(TFLOAT a_fDeltaTime)
{
    m_oTrapFX.Update(a_fDeltaTime);
    m_oSmallLeavesFX.Update(a_fDeltaTime);
    m_oLargeLeavesFX.Update(a_fDeltaTime);
    if (UpdateTrapped(a_fDeltaTime))
        return;

    UpdateMovement(a_fDeltaTime);
    if (ACameraManager::ms_pSingleton->m_iCurrentCamera != ACameraManager::CAMERA_Scripted)
        UpdateFacing(a_fDeltaTime);
    UpdateJumping(a_fDeltaTime);
    UpdateFidget(a_fDeltaTime);
    UpdateFloating(a_fDeltaTime);
    UpdateLost(a_fDeltaTime);
    UpdateAICombo(a_fDeltaTime);
    UpdateAttack(a_fDeltaTime);
    if (m_bHuman) {
        ReportJump(this);
        UpdateClimbing(a_fDeltaTime);
        UpdateCatapult(a_fDeltaTime);
        UpdatePound(a_fDeltaTime);
        UpdateUse(a_fDeltaTime);
        UpdateSwap(a_fDeltaTime);
        UpdateDeath(a_fDeltaTime);
        UpdateButtons();
        UpdateKnock(a_fDeltaTime);
        UpdateShell(a_fDeltaTime);
    }
    m_uiPlayerFlags &= ~FLAG_NoRespawnPoint;
    m_uiZoneFlags &= ~(ZONEFLAG_Walk | ZONEFLAG_NoJump);
    m_uiPlayerFlags &= ~(FLAG_InWind | FLAG_InBobbingWind | FLAG_InQuicksand | FLAG_Balancing);

    TVector4 vOldPosition = GetPosition();
    ACharEntity::Tick(a_fDeltaTime);
    if (GetMotor()->m_iState == 2 && ((ABaseEntity *)GetMotor()->m_pGroundObject)->IsFlagged(AEntityFlags::FLAG_BounceMat))
        m_uiPlayerFlags |= FLAG_Bounced;
    else if (GetMotor()->m_pGroundObject || GetMotor()->m_iState == 1)
        m_uiPlayerFlags &= ~FLAG_Bounced;

    if (!HasPlayerFlag(FLAG_NoRespawnPoint) && !m_bInDeathZone && TVector4::DistanceSqXZ(m_vRespawnPoint, GetPosition()) > g_fEpsilon) {
        AGndMotorComponent *pMotor = GetMotor();
        if (pMotor->IsOnGround(g_fOnGroundTime) && pMotor->m_iState == 1 && (pMotor->m_uiFlags & 0x10)) {
            m_vRespawnPoint = vOldPosition;
            m_vRespawnPoint.y -= 0.1f;
        }
    }
    if (!m_bMoved)
        UpdateShadow();
}

void APlayerEntity::UpdateShadow()
{
    if (IsFlagged(AEntityFlags::FLAG_Visible))
        m_oShadow.Update(GetPosition(), GetCollisionObject(), IsFlagged(AEntityFlags::FLAG_Moved));
}

void APlayerEntity::PreRenderUpdate()
{
    ACharEntity::PreRenderUpdate();
    if (IsFloatState(m_iEntityState) == TTRUE) {
        TMatrix44 oMatrix = GetTransform();
        TVector3 vEuler;
        GetEulerXYZ(oMatrix, vEuler);
        oMatrix.Identity();
        vEuler.z += m_vTilt.x;
        vEuler.x -= m_vTilt.y;
        oMatrix.RotateX(vEuler.x);
        oMatrix.RotateZ(vEuler.z);
        oMatrix.RotateY(vEuler.y + g_fPi);
        TVector4 vOffset = TVector4::VEC_ZERO;
        if (HasPlayerFlag(FLAG_InBobbingWind) == TTRUE)
            vOffset.y = ms_pData->m_fWindBob * (Sine(m_fBobTime * ms_pData->m_fWindBobSpeed - g_fHalfPi) * 0.5f + 0.5f);
        oMatrix.SetTranslation(GetPosition() + vOffset);
        GetModelComponent()->m_pModelInstance->SetMatrix(oMatrix);
    }
}

void APlayerEntity::UpdateCatapult(TFLOAT a_fDeltaTime)
{
    TVector2 vStick;
    if (!m_bHuman)
        return;
    const States *pStates = GetStates();
    if (pStates->m_iCatapult == m_iEntityState) {
        if (IsAttackPressed(this) == TTRUE) {
            m_uiButtons |= BUTTON_Attack;
            APropCatapult::UseData oUse(APropCatapult::USE_Fire);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Catapult, &oUse);
            m_pUsable->HandleEntityIO(this, oPacket);
        } else if (IsSpecialPressed(this) == TTRUE) {
            m_uiButtons |= BUTTON_Special;
            APropCatapult::UseData oUse(APropCatapult::USE_Fire);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Catapult, &oUse);
            m_pUsable->HandleEntityIO(this, oPacket);
        } else if (IsJumpPressed(this) == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            APropCatapult::UseData oUse(APropCatapult::USE_Fire);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Catapult, &oUse);
            m_pUsable->HandleEntityIO(this, oPacket);
        }
        AInputManager2::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
        ((APropCatapult *)m_pUsable)->m_vStick = vStick;
    } else if (pStates->m_iCatapultFire == m_iEntityState) {
        if (GetTimeInState() >= GetPoseController()->GetPoseLength(pStates->m_iCatapultFire))
            SetState(pStates->m_iCatapult);
        AInputManager2::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
        ((APropCatapult *)m_pUsable)->m_vStick = vStick;
    }
}

void APlayerEntity::UpdateMovement(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (m_bHuman) {
        if (HasStick(this) && CanMove() == TTRUE) {
            TVector4 vDirection = TVector4::VEC_ZERO;
            GetStickDirection(vDirection);
            TVector2 vStick;
            AInputManager2::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
            TFLOAT fStick = vStick.Magnitude();
            if (!HasZoneFlag(ZONEFLAG_Walk) && fStick >= ms_pData->m_fRunStick) {
                GetMotor()->m_fSpeed = ms_pData->m_fRunSpeed * GetSpeedFactor();
                if (IsMoveState(m_iEntityState))
                    SetState(pStates->m_iRun);
                else if (pStates->m_iShellIdle == m_iEntityState || pStates->m_iShellReady == m_iEntityState)
                    SetState(pStates->m_iShellRun);
            } else {
                GetMotor()->m_fSpeed = ms_pData->m_fWalkSpeed * GetSpeedFactor();
                if (IsMoveState(m_iEntityState)) {
                    if (HasPlayerFlag(FLAG_InQuicksand))
                        SetState(pStates->m_iQuicksandWalk);
                    else
                        SetState(pStates->m_iWalk);
                } else if (pStates->m_iShellIdle == m_iEntityState || pStates->m_iShellReady == m_iEntityState) {
                    SetState(HasPlayerFlag(FLAG_InQuicksand) ? pStates->m_iQuicksandWalk : pStates->m_iShellRun);
                }
            }
            vDirection *= ms_pData->m_fAcceleration;
            GetMotor()->SetAcceleration(vDirection);
        } else if (m_iEntityState == pStates->m_iWalk || m_iEntityState == pStates->m_iRun) {
            if (m_fRunTime > ms_pData->m_fSkidRunTime) {
                SetState(pStates->m_iRunStop);
            } else {
                m_fRunTime = 0.0f;
                SetState(HasPlayerFlag(FLAG_Balancing) ? pStates->m_iBalance : pStates->m_iIdle);
            }
        } else if (m_iEntityState == pStates->m_iShellRun) {
            m_fRunTime = 0.0f;
            SetState(pStates->m_iShellIdle);
        } else if (m_iEntityState == pStates->m_iQuicksandWalk) {
            m_fRunTime = 0.0f;
            SetState(pStates->m_iQuicksandIdle);
        }

        if (m_iEntityState == pStates->m_iRunStop) {
            if (GetTimeInState() > GetPoseController()->GetPoseLength(pStates->m_iRunStop))
                SetState(HasPlayerFlag(FLAG_Balancing) ? pStates->m_iBalance : pStates->m_iIdle);
        } else if (GetMotor()->m_fCurrentSpeed > ms_pData->m_fWalkSpeed + 0.1f) {
            m_fRunTime += a_fDeltaTime;
        }
    } else if (pStates->m_iIdle == m_iEntityState) {
        if (GetPathfinding()->GetNavigator()->IsMoving() || m_bMoved) {
            if (GetMotor()->m_fCurrentSpeed > ms_pData->m_fWalkSpeed + 0.1f || (m_bMoved && m_bMovedWalking == TTRUE)) {
                SetState(pStates->m_iRun);
            } else {
                TBOOL bWalking = GetMotor()->m_fCurrentSpeed > g_fMinSpeed && GetMotor()->m_fCurrentSpeed <= ms_pData->m_fWalkSpeed;
                if (bWalking || (m_bMoved && !m_bMovedWalking))
                    SetState(pStates->m_iWalk);
            }
        }
    }
}

void APlayerEntity::FindFreePosition(TVector4 &a_rvPosition)
{
    const TFLOAT fRange = 5.0f;
    a_rvPosition.y -= 0.01f;
    TVector4 vStart = a_rvPosition;
    TVector4 vNormal;
    TVector4 vOffset = a_rvPosition;
    TFLOAT fDistance = fRange;
    if (ACollisionManager2::GetSingleton()->CollideRayUp(fDistance, GetCollisionObject(), vOffset, a_rvPosition, vNormal) == TTRUE) {
        a_rvPosition.y -= 0.01f;
        if (CanOccupyPosition(a_rvPosition) == TTRUE)
            return;
    }
    // Along a spiral.
    vOffset.Set(0.3f, 0.0f, 0.0f, 1.0f);
    TVector4 vSpeed(0.0f, 0.0f, 0.3f);
    for (TINT i = 0; i < 20; i++) {
        fDistance = 5.0f;
        TVector4 vTry = vStart + vOffset;
        if (ACollisionManager2::GetSingleton()->CollideRayUp(fDistance, GetCollisionObject(), vTry, a_rvPosition, vNormal) == TTRUE) {
            a_rvPosition.y -= 0.01f;
            if (CanOccupyPosition(a_rvPosition) == TTRUE)
                return;
        }
        for (TINT j = 0; j < 6; j++) {
            TVector4 vPull = vOffset / vOffset.Magnitude();
            vPull *= 0.3f;
            vSpeed -= vPull * 0.25f;
            TVector4 vPush = vSpeed / vSpeed.Magnitude();
            vPush *= 0.015f;
            vSpeed += vPush;
            vOffset += vSpeed * 0.25f;
        }
    }
    a_rvPosition = vStart;
}

TBOOL APlayerEntity::CanClimbOn(ABaseEntity *a_pEntity, const TVector4 &a_rcNormal)
{
    if (a_pEntity && a_pEntity->IsA(&APropClimbable::ms_oClass)) {
        // Not on its narrow sides.
        if (TMath::Abs(a_pEntity->GetCollisionObject()->m_oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).DotProduct3(a_rcNormal)) > 0.9f) {
            if (a_pEntity->GetCollisionObject()->GetHalfSize().x < a_pEntity->GetCollisionObject()->GetHalfSize().z)
                return TTRUE;
        } else if (TMath::Abs(a_pEntity->GetCollisionObject()->m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD).DotProduct3(a_rcNormal)) > 0.9f) {
            if (a_pEntity->GetCollisionObject()->GetHalfSize().z < a_pEntity->GetCollisionObject()->GetHalfSize().x)
                return TTRUE;
        }
    }
    return TFALSE;
}

void APlayerEntity::UpdateClimbing(TFLOAT a_fDeltaTime)
{
    const ClimbStates *pStates = GetClimbStates();
    if (CanClimb() == TTRUE) {
        // Does it touch something to climb?
        AMoveHelperTouchList &rTouched = GetMotor()->m_oTouched;
        for (TINT i = 0; i < rTouched.Size(); i++) {
            if (CanClimbOn((ABaseEntity *)rTouched.GetItem(i).m_pObject->GetOwner(), rTouched.GetItem(i).m_vNormal) == TTRUE) {
                ABaseEntity *pClimbable = (ABaseEntity *)rTouched.GetItem(i).m_pObject->GetOwner();
                TFLOAT fTop = pClimbable->GetCollisionObject()->GetCenter().y - pClimbable->GetCollisionObject()->GetHalfSize().y;
                if (GetCollisionObject()->GetCenter().y - GetCollisionObject()->GetHalfSize().y > fTop) {
                    m_vClimbNormal = rTouched.GetItem(i).m_vNormal;
                    m_pClimbable = pClimbable;
                    SetState(pStates->m_iIdle);
                }
            }
        }

        // Did it just walk off an edge with something to climb below it?
        ANotClimbableFunctor oFunctor;
        TFLOAT fDistance = 0.2f;
        TVector4 vStart = GetPosition();
        vStart.y -= 0.01f;
        TVector4 vHalfSize = GetCollisionObject()->GetHalfSize();
        vHalfSize.y = 0.2f;
        TVector4 vGroundNormal;
        TFLOAT fGroundStep;
        TBOOL bOnGround = TFALSE;
        if (GetMotor()->m_fCurrentSpeed > g_fMinSpeed)
            bOnGround = ACollisionManager2::GetSingleton()->CollideSweptAABB(vStart, vHalfSize, TVector4::VEC_POSY, fDistance, vGroundNormal, 0.0f, fGroundStep,
                                                                  TNULL, &oFunctor, 2, -0xB1, 0x27) != TNULL;
        if (HasPlayerFlag(FLAG_AtWall) && !bOnGround) {
            TVector4 vNormal;
            TFLOAT fRange = GetCollisionObject()->GetHalfSize().y * 2.0f + 0.4f;
            TFLOAT fStep;
            ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptAABB(GetCollisionObject()->GetCenter(), GetCollisionObject()->GetHalfSize(),
                                                                           TVector4::VEC_POSY, fRange, vNormal, 0.0f, fStep,
                                                                           GetCollisionObject(), TNULL, 0, -0xB1, 0x27);
            if (!pHit) {
                fRange = GetMotor()->m_fCurrentSpeed * a_fDeltaTime + 0.1f;
                TVector4 vBack = GetMotor()->GetVelocity();
                vBack.y = 0.0f;
                vBack.Divide(-vBack.Magnitude());
                TVector4 vBelow = GetCollisionObject()->GetCenter();
                vBelow.y += GetCollisionObject()->GetHalfSize().y * 2.0f + 0.4f;
                pHit = ACollisionManager2::GetSingleton()->CollideSweptAABB(vBelow, GetCollisionObject()->GetHalfSize(), vBack, fRange, vNormal, 0.0f, fStep,
                                                                 GetCollisionObject(), TNULL, 0, -0xB1, 0x27);
                if (pHit && CanClimbOn((ABaseEntity *)pHit->GetOwner(), vNormal)) {
                    SetPosition(GetPosition() + vNormal * (0.1f - fRange));
                    m_vClimbNormal = vNormal;
                    m_pClimbable = (ABaseEntity *)pHit->GetOwner();
                    SetState(pStates->m_iClimbDown);
                    TVector4 vVelocity = TVector4::VEC_ZERO;
                    TFLOAT fTime = GetStateComponent()->GetStateLength(m_iEntityState);
                    vVelocity.y += (GetCollisionObject()->GetHalfSize().y * 2.0f + 0.4f) / fTime;
                    GetMotor()->Launch(vVelocity, fTime, 0.0f, TFALSE);
                }
            }
        }
        if (bOnGround)
            m_uiPlayerFlags |= FLAG_AtWall;
        else
            m_uiPlayerFlags &= ~FLAG_AtWall;
    }

    if (IsClimbState(m_iEntityState) == TTRUE && m_iEntityState != pStates->m_iClimbOff && m_iEntityState != pStates->m_iClimbDown &&
        m_iEntityState != pStates->m_iLeapFall) {
        TBOOL bAtTop = TFALSE;
        TFLOAT fTop = m_pClimbable->GetCollisionObject()->GetCenter().y - m_pClimbable->GetCollisionObject()->GetHalfSize().y;
        TFLOAT fBottom = m_pClimbable->GetCollisionObject()->GetCenter().y + m_pClimbable->GetCollisionObject()->GetHalfSize().y;
        if (GetCollisionObject()->GetCenter().y - GetCollisionObject()->GetHalfSize().y < fTop) {
            // Is there room above the edge?
            bAtTop = TTRUE;
            TFLOAT fDistance = 0.2f;
            TVector4 vHalfSize = GetCollisionObject()->GetHalfSize();
            TVector4 vPosition = GetPosition();
            vPosition.y = fTop - fDistance - 0.1f;
            vHalfSize.y = 0.1f;
            vPosition -= m_vClimbNormal * GetCollisionObject()->GetHalfSize().z * 2.0f;
            TVector4 vNormal;
            TFLOAT fStep;
            if (ACollisionManager2::GetSingleton()->CollideSweptAABB(vPosition, vHalfSize, TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fStep,
                                                          GetCollisionObject(), TNULL, 0, m_iCollisionMask, 0x27))
                vPosition.y += fDistance - 0.02f + vHalfSize.y;
            else
                vPosition.y = fTop - 0.02f;
            if (CanOccupyPosition(vPosition) == TTRUE) {
                SetState(GetClimbStates()->m_iClimbOff);
                TVector4 vVelocity = TVector4::VEC_ZERO;
                TFLOAT fTime = GetStateComponent()->GetStateLength(m_iEntityState);
                vVelocity.y = (vPosition.y - GetPosition().y) / fTime;
                GetMotor()->SetCustomGravity(0.0f);
                GetMotor()->Launch(vVelocity, fTime, 0.0f, TFALSE);
            }
        }
        if (GetCollisionObject()->GetCenter().y + GetCollisionObject()->GetHalfSize().y > fBottom && GetMotor()->GetVelocity().y > 0.0f) {
            SetState(GetMoveState());
            return;
        }

        // It can't go past the ends of the wall.
        TBOOL bAtEnd = TFALSE;
        TINT iAxis = TMath::Abs(m_pClimbable->GetCollisionObject()->m_oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).DotProduct3(m_vClimbNormal)) >=
                             1.0f - g_fEpsilon
                         ? 2
                         : 0;
        TVector4 vOffset = m_pClimbable->GetCollisionObject()->m_oMatrix.AsBasisVector4((BASISVECTOR)iAxis) *
                  m_pClimbable->GetCollisionObject()->GetHalfSize()[iAxis];
        TPlane oPlane1(m_pClimbable->GetCollisionObject()->m_oMatrix.AsBasisVector4((BASISVECTOR)iAxis),
                       m_pClimbable->GetCollisionObject()->GetCenter() + vOffset);
        TPlane oPlane2(m_pClimbable->GetCollisionObject()->m_oMatrix.AsBasisVector4((BASISVECTOR)iAxis),
                       m_pClimbable->GetCollisionObject()->GetCenter() - vOffset);
        TVector4 vEnd = TVector4::VEC_ZERO;
        if (GetSide(oPlane1, GetPosition()) == GetSide(oPlane2, GetPosition())) {
            bAtEnd = TTRUE;
            TMatrix44 *pMatrix = &m_pClimbable->GetCollisionObject()->m_oMatrix;
            vEnd = pMatrix->AsBasisVector4((BASISVECTOR)iAxis);
            if (GetSide(oPlane1, GetPosition()) <= 0.0f)
                vEnd.Negate3();
        }

        if (HasStick(this) == TTRUE) {
            TVector4 vMove = TVector4::VEC_ZERO;
            GetStickDirection(vMove);
            TVector4 vDirection = vMove;
            TFLOAT fLength = vDirection.NormaliseMag();
            TFLOAT fDot = vDirection.DotProduct3(m_vClimbNormal);
            if (!GetMotor()->IsOnGround(g_fOnGroundTime) || fDot < 0.0f) {
                // Towards the wall is up.
                vMove -= m_vClimbNormal * fLength * fDot;
                if (!bAtTop || fDot > 0.0f) {
                    vMove.y = fLength * fDot;
                } else if (m_iEntityState != pStates->m_iClimbOff) {
                    TVector4 vVelocity = GetMotor()->GetVelocity();
                    if (vVelocity.y < 0.0f)
                        vVelocity.y = 0.0f;
                    GetMotor()->SetVelocity(vVelocity);
                }
                if (bAtEnd == TTRUE) {
                    vDirection = vMove;
                    fLength = vDirection.NormaliseMag();
                    fDot = TVector4::DotProduct3(vDirection, vEnd);
                    if (fDot > 0.0f)
                        vMove -= vEnd * fLength * fDot;
                    TVector4 vVelocity = GetMotor()->GetVelocity();
                    vDirection = vVelocity;
                    fLength = vDirection.NormaliseMag();
                    fDot = TVector4::DotProduct3(vDirection, vEnd);
                    if (fDot > 0.0f) {
                        vVelocity -= vEnd * fLength * fDot;
                        GetMotor()->SetVelocity(vVelocity);
                    }
                }
            } else {
                SetState(GetMoveState());
            }
            vMove *= ms_pData->m_fAcceleration;
            GetMotor()->SetAcceleration(vMove);
        }
    }

    if (IsClimbState(m_iEntityState)) {
        const ClimbStates *pClimb = GetClimbStates();
        if (pClimb->m_iClimbDown == m_iEntityState) {
            if (HasStateTimedOut() == TTRUE)
                SetState(GetClimbState());
        } else if (pClimb->m_iClimbOff == m_iEntityState) {
            if (HasStateTimedOut() == TTRUE) {
                GetMotor()->m_uiFlags &= ~1;
                SetState(GetMoveState());
                TVector4 vVelocity = m_vClimbNormal;
                TFLOAT fTime = 0.166f;
                vVelocity.Negate3();
                vVelocity.Multiply(GetCollisionObject()->GetHalfSize().z * 2.0f / fTime);
                vVelocity.y = -1.0f;
                GetMotor()->Launch(vVelocity, fTime, 0.0f, TTRUE);
            }
        } else if (pClimb->m_iLeap == m_iEntityState) {
            if (HasStateTimedOut() == TTRUE)
                SetState(pStates->m_iLeapFall);
        } else if (pClimb->m_iLeapFall == m_iEntityState) {
            if (HasStateTimedOut() == TTRUE)
                SetState(GetClimbState());
        } else {
            SetState(GetClimbState());
        }
    }
}

void APlayerEntity::UpdateJumping(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (IsJumpPressed(this) == TTRUE) {
        if (CanJump() == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            if (IsClimbState(m_iEntityState) == TTRUE) {
                TVector4 vDirection = TVector4::VEC_ZERO;
                GetStickDirection(vDirection);
                TFLOAT fDot = vDirection.DotProduct3(m_vClimbNormal);
                if (HasStick(this) && fDot < -0.8f) {
                    // Up along the wall.
                    TFLOAT fTime = GetStateComponent()->GetStateLength(GetClimbStates()->m_iLeap);
                    TVector4 vVelocity = TVector4::VEC_ZERO;
                    TFLOAT fGravity = GetMotor()->GetGravity();
                    TFLOAT fHalfTime = fTime * 0.5f;
                    vVelocity.y = fGravity * fHalfTime - ms_pData->m_fWallLeapHeight / fTime;
                    GetMotor()->Launch(vVelocity, fTime, GetMotor()->GetGravity(), TFALSE);
                    SetState(GetClimbStates()->m_iLeap);
                    return;
                }
                GetMotor()->SetFacing(m_vClimbNormal);
                GetMotor()->SetVelocity(m_vClimbNormal * ms_pData->m_fWallJumpSpeed);
            }
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunJump : pStates->m_iJump);
        } else if (CanDoubleJump() == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunDoubleJump : pStates->m_iDoubleJump);
        } else if (HasPlayerFlag(FLAG_InQuicksand) == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            SetState(pStates->m_iQuicksandJump);
        }
    }

    TINT iState = m_iEntityState;
    if (pStates->m_iJump == iState || pStates->m_iRunJump == iState || pStates->m_iDoubleJump == iState || pStates->m_iRunDoubleJump == iState ||
        pStates->m_iBounce == iState || pStates->m_iRunBounce == iState) {
        TFLOAT fTime = g_fLanded / ms_pData->m_fJumpSpeed;
        if (GetMotor()->GetVelocity().y >= -g_fEpsilon ||
            (m_fStateTime - a_fDeltaTime > fTime && GetMotor()->IsOnGround(g_fLanded) == TTRUE)) {
            if (pStates->m_iJump == iState)
                SetState(pStates->m_iJumpFall);
            else if (pStates->m_iRunJump == iState)
                SetState(pStates->m_iRunJumpFall);
            else if (pStates->m_iDoubleJump == iState)
                SetState(pStates->m_iDoubleJumpFall);
            else if (pStates->m_iRunDoubleJump == iState)
                SetState(pStates->m_iRunDoubleJumpFall);
            else if (pStates->m_iBounce == iState)
                SetState(pStates->m_iBounceFall);
            else if (pStates->m_iRunBounce == iState)
                SetState(pStates->m_iRunBounceFall);
        }
    } else if (pStates->m_iJumpFall == iState || pStates->m_iRunJumpFall == iState || pStates->m_iDoubleJumpFall == iState ||
               pStates->m_iRunDoubleJumpFall == iState || pStates->m_iBounceFall == iState || pStates->m_iRunBounceFall == iState ||
               pStates->m_iFall == iState) {
        if (GetMotor()->IsOnGround(g_fLanded) == TTRUE) {
            if (pStates->m_iJumpFall == iState || pStates->m_iBounceFall == iState)
                SetState(pStates->m_iJumpLand);
            else if (pStates->m_iRunJumpFall == iState || pStates->m_iRunBounceFall == iState)
                SetState(pStates->m_iRunJumpLand);
            else if (pStates->m_iDoubleJumpFall == iState)
                SetState(pStates->m_iDoubleJumpLand);
            else if (pStates->m_iRunDoubleJumpFall == iState)
                SetState(pStates->m_iRunDoubleJumpLand);
            else if (pStates->m_iFall == iState)
                SetState(pStates->m_iFallLand);
        }
    } else if (pStates->m_iRunJumpLand == iState || pStates->m_iRunDoubleJumpLand == iState || pStates->m_iFallLand == iState) {
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
    } else if (pStates->m_iJumpLand == iState || pStates->m_iDoubleJumpLand == iState) {
        if (HasStateTimedOut() == TTRUE || GetMotor()->m_fCurrentSpeed > g_fMinSpeed)
            SetState(GetMoveState());
    } else if (pStates->m_iQuicksandJump == iState) {
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
    } else if (!GetMotor()->IsOnGround(g_fNearGround) && IsMoveState(iState) == TTRUE) {
        m_fFallTime += a_fDeltaTime;
        if (m_fFallTime > 0.1f && GetMotor()->m_fCurrentSpeed > g_fMinSpeed)
            SetState(pStates->m_iFall);
    } else {
        m_fFallTime = 0.0f;
    }
}

void APlayerEntity::Unk115(TFLOAT a_fDeltaTime) {}

void APlayerEntity::UpdateAICombo(TFLOAT a_fDeltaTime)
{
    if (!m_bHuman && !HasPlayerFlag(FLAG_NextAttack) && CanGoOnAttacking() == TTRUE) {
        if (((APlayerBehaviour *)GetBehaviour())->IsSelectedEnemyInRange())
            m_uiPlayerFlags |= FLAG_NextAttack;
        else
            m_uiPlayerFlags &= ~FLAG_NextAttack;
    }
}

// Is it thrown, and still moving? Not a member: the motor's own file would have
// its constant.
static inline TBOOL IsLaunched(const AGndMotorComponent *a_pMotor)
{
    return a_pMotor->m_fLaunchTime > 0.0f && a_pMotor->m_vVelocity.MagnitudeSq() > 0.0f;
}

void APlayerEntity::UpdateAttack(TFLOAT a_fDeltaTime)
{
    if ((HasPlayerFlag(FLAG_NextAttack) || IsAttackPressed(this) == TTRUE) && CanGoOnAttacking() == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        m_uiPlayerFlags &= ~(FLAG_Attacking | FLAG_NextAttack);
        if (!m_pTarget || (m_pTarget->IsA(&ACharEntity::ms_oClass) && ((ACharEntity *)m_pTarget)->IsDead()))
            FindTarget(GetTargetRange(), GetTargetMinDot(), GetTargetAngle());
        m_iAttackState = GetNextAttackState(m_iAttackState);
        m_iNumAttacks++;
        SetState(m_iAttackState);
    }
    if (IsAttackPressed(this) == TTRUE && IsComboState(m_iEntityState) == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        m_uiPlayerFlags |= FLAG_NextAttack;
    }
    if (IsAttackPressed(this) == TTRUE && CanAttack() == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        FindTarget(GetTargetRange(), GetTargetMinDot(), GetTargetAngle());
        m_iAttackState = GetFirstAttackState();
        m_iNumAttacks = 1;
        m_uiPlayerFlags &= ~FLAG_NextAttack;
        m_uiPlayerFlags |= FLAG_Attacking;
        SetState(m_iAttackState);
    }
    if (IsSpecialPressed(this) == TTRUE && CanUseSpecial() == TTRUE) {
        m_uiButtons |= BUTTON_Special;
        TFLOAT fRange = AGameEventManager::ms_pSingleton->m_iLevel == 9 ? ms_pData->m_fLevel9SpecialRange : GetSpecialRange();
        FindTarget(fRange, GetSpecialMinDot(), GetSpecialAngle());
        SetState(GetSpecialState());
        if (m_bHuman == TTRUE)
            m_pEntry->UseEnergy(GetSpecialCost());
    }
    if (IsComboState(m_iEntityState) == TTRUE && IsLaunched(GetMotor()) == TTRUE) {
        // Don't lunge off an edge.
        TVector4 vPosition = GetPosition();
        AGroundFunctor oFunctor;
        TFLOAT fDistance = 1.0f;
        vPosition.y -= 0.1f;
        if (!ACollisionManager2::GetSingleton()->CollideRaySolidFast(vPosition, TVector4::VEC_POSY, fDistance, GetCollisionObject(), &oFunctor, 0, m_iCollisionMask,
                                                       0x27))
            GetMotor()->SetVelocity(TVector4::VEC_ZERO);
    }
}

TBOOL APlayerEntity::CanGoOnAttacking()
{
    if (IsTrapped() != TTRUE && (HasPlayerFlag(FLAG_HasHit) || HasPlayerFlag(FLAG_Attacking) || s_cvUnlimitedChaining.GetBool()) &&
        GetMotor()->IsOnGround(g_fNearGround))
        return CanChainFromState(m_iEntityState);
    return TFALSE;
}

void APlayerEntity::UpdateEnergyUse(TFLOAT a_fDeltaTime)
{
    if (m_pEntry->m_fEnergy == ms_pData->m_fMaxEnergy && IsUsePressed(this) == TTRUE) {
        m_uiButtons |= BUTTON_Use;
        m_pEntry->UseEnergy(m_pEntry->m_fEnergy);
    }
}

void APlayerEntity::UpdateUse(TFLOAT a_fDeltaTime)
{
    if (IsUsePressed(this) == TTRUE && CanUse() == TTRUE) {
        m_uiButtons |= BUTTON_Use;
        FindUsable();
        if (m_pUsable)
            m_pUsable->HandleEntityIO(this, AEntityIOPacket(AEntityIOPacket::MESSAGE_Use, TNULL));
    }
}

TVector4 APlayerEntity::GetDesiredFacing()
{
    if (IsClimbState(m_iEntityState) == TTRUE)
        return m_vClimbNormal * -1.0f;
    if (IsCatapultState(m_iEntityState) == TTRUE)
        return (const TVector4 &)GetTransform().m_f31;
    if (IsAttackState(m_iEntityState) == TTRUE && m_pTarget) {
        TVector4 vDirection = m_pTarget->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        return vDirection;
    }
    if (IsFloatState(m_iEntityState) == TTRUE) {
        if (HasStick(this) == TTRUE)
            return GetMotor()->m_vFacing;
        return (const TVector4 &)GetTransform().m_f31;
    }
    return GetMotor()->m_vFacing;
}

TINT APlayerEntity::GetMoveState()
{
    const States *pStates = GetStates();
    if (HasStick(this) == TTRUE) {
        TVector2 vStick;
        AInputManager2::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
        TFLOAT fStick = vStick.Magnitude();
        if (m_pShell)
            return pStates->m_iShellRun;
        if (HasZoneFlag(ZONEFLAG_Walk) == TTRUE || fStick < ms_pData->m_fRunStick) {
            if (HasPlayerFlag(FLAG_InQuicksand))
                return pStates->m_iQuicksandWalk;
            return pStates->m_iWalk;
        }
        return pStates->m_iRun;
    }
    if (m_pShell)
        return pStates->m_iShellIdle;
    if (HasPlayerFlag(FLAG_InQuicksand))
        return pStates->m_iQuicksandIdle;
    if (HasPlayerFlag(FLAG_Balancing))
        return pStates->m_iBalance;
    return pStates->m_iIdle;
}

TINT APlayerEntity::GetClimbState()
{
    const ClimbStates *pStates = GetClimbStates();
    AGndMotorComponent *pMotor = GetMotor();
    if (pMotor->GetVelocity().MagnitudeSq() < 0.05f)
        return pStates->m_iIdle;
    TVector4 vSide;
    vSide.CrossProduct(m_vClimbNormal, TVector4::VEC_POSY);
    TVector4 vDirection = pMotor->GetVelocity();
    vDirection.Normalise();
    TFLOAT fDot = vDirection.x * vSide.x + vDirection.z * vSide.z;
    if (TMath::Abs(fDot) > TMath::Abs(vDirection.y)) {
        if (fDot < 0.0f)
            return pStates->m_iLeft;
        return pStates->m_iRight;
    }
    if (vDirection.y < 0.0f)
        return pStates->m_iUp;
    return pStates->m_iDown;
}

TBOOL APlayerEntity::CanBounce()
{
    if (IsTrapped())
        return TFALSE;
    if (IsMoveState(m_iEntityState) == TTRUE)
        return TTRUE;
    GetStates();
    if (IsJumpState(m_iEntityState))
        return TTRUE;
    return CanJumpFromState(m_iEntityState) == TTRUE;
}

TBOOL APlayerEntity::CanJump()
{
    if (IsTrapped() || HasZoneFlag(ZONEFLAG_NoJump))
        return TFALSE;
    if (IsClimbState(m_iEntityState) == TTRUE && m_iEntityState != GetClimbStates()->m_iClimbDown && m_iEntityState != GetClimbStates()->m_iClimbOff &&
        m_iEntityState != GetClimbStates()->m_iLeap && m_iEntityState != GetClimbStates()->m_iLeapFall)
        return TTRUE;
    if (m_bInDeathZone == TTRUE)
        return TFALSE;
    const States *pStates = GetStates();
    if (m_iEntityState == pStates->m_iBounce || m_iEntityState == pStates->m_iBounceFall || m_iEntityState == pStates->m_iRunBounce ||
        m_iEntityState == pStates->m_iRunBounceFall)
        return TTRUE;
    if (GetMotor()->m_iState == 2 && ((((ABaseEntity *)GetMotor()->m_pGroundObject)->GetFlags() & AEntityFlags::FLAG_AI) ||
                                      (((ABaseEntity *)GetMotor()->m_pGroundObject)->GetFlags() & AEntityFlags::FLAG_Player) ||
                                      ((ABaseEntity *)GetMotor()->m_pGroundObject)->IsFlagged(AEntityFlags::FLAG_Enemy)))
        return TFALSE;
    if (IsMoveState(m_iEntityState) == TTRUE || m_iEntityState == pStates->m_iJumpLand || m_iEntityState == pStates->m_iRunJumpLand ||
        m_iEntityState == pStates->m_iDoubleJumpLand || m_iEntityState == pStates->m_iRunDoubleJumpLand || m_iEntityState == pStates->m_iFall ||
        m_iEntityState == pStates->m_iFallLand)
        return TTRUE;
    return CanJumpFromState(m_iEntityState) == TTRUE;
}

TBOOL APlayerEntity::CanMove()
{
    if (IsClimbState(m_iEntityState) != TTRUE && IsRecoilState(m_iEntityState) != TTRUE && IsDeadState(m_iEntityState) != TTRUE && IsComboState(m_iEntityState) != TTRUE && IsTrapped() != TTRUE && IsCatapultState(m_iEntityState) != TTRUE && GetStates()->m_iShellPickUp != m_iEntityState && GetStates()->m_iShellReady != m_iEntityState && IsPoundState(m_iEntityState) != TTRUE && GetStates()->m_iQuicksandJump != m_iEntityState) {
        if (m_bInDeathZone == TTRUE)
            return TFALSE;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL APlayerEntity::CanDoubleJump()
{
    if (m_bInDeathZone == TTRUE)
        return TFALSE;
    const States *pStates = GetStates();
    TINT iState = m_iEntityState;
    if (!GetMotor()->IsOnGround(g_fNearGround) &&
        (iState == pStates->m_iJump || iState == pStates->m_iJumpFall || iState == pStates->m_iRunJump || iState == pStates->m_iRunJumpFall ||
         iState == pStates->m_iBounce || iState == pStates->m_iRunBounce) &&
        !HasZoneFlag(ZONEFLAG_NoJump))
        return TTRUE;
    if (!GetMotor()->IsOnGround(g_fOnGroundTime) && IsRecoilState(m_iEntityState) && HasPlayerFlag(FLAG_CanDoubleJump) &&
        (!m_bHuman || m_pEntry->m_iHealth > 0))
        return TTRUE;
    return TFALSE;
}

TBOOL APlayerEntity::IsJumpState(TINT a_iState)
{
    const States *pStates = GetStates();
    TBOOL bResult = TFALSE;
    if (a_iState == pStates->m_iJump || a_iState == pStates->m_iJumpFall || a_iState == pStates->m_iJumpLand || a_iState == pStates->m_iRunJump ||
        a_iState == pStates->m_iRunJumpFall || a_iState == pStates->m_iRunJumpLand || a_iState == pStates->m_iDoubleJump ||
        a_iState == pStates->m_iDoubleJumpFall || a_iState == pStates->m_iDoubleJumpLand || a_iState == pStates->m_iRunDoubleJump ||
        a_iState == pStates->m_iRunDoubleJumpFall || a_iState == pStates->m_iRunDoubleJumpLand || a_iState == pStates->m_iBounce ||
        a_iState == pStates->m_iRunBounce || a_iState == pStates->m_iBounceFall || a_iState == pStates->m_iRunBounceFall)
        bResult = TTRUE;
    return bResult;
}

TBOOL APlayerEntity::CanAttack()
{
    if (IsTrapped() || !GetMotor()->IsOnGround(g_fNearGround))
        return TFALSE;
    if (IsMoveState(m_iEntityState) == TTRUE)
        return TTRUE;
    return CanAttackFromState(m_iEntityState) == TTRUE;
}

TBOOL APlayerEntity::CanUseSpecial()
{
    if (IsTrapped() || m_bInDeathZone || (m_bHuman && GetSpecialCost() * m_pEntry->GetEnergyFactor() > m_pEntry->m_fEnergy))
        return TFALSE;
    if (IsMoveState(m_iEntityState) == TTRUE || IsJumpState(m_iEntityState) == TTRUE || GetStates()->m_iFall == m_iEntityState)
        return TTRUE;
    return CanAttackFromState(m_iEntityState) == TTRUE;
}

TBOOL APlayerEntity::CanUse()
{
    if (!GetMotor()->IsOnGround(g_fNearGround) && !IsCatapultState(m_iEntityState))
        return TFALSE;
    TINT iState = m_iEntityState;
    if (IsMoveState(iState) == TTRUE)
        return TTRUE;
    if (CanUseFromState(iState) == TTRUE)
        return TTRUE;
    return GetStates()->m_iCatapult == iState;
}

void APlayerEntity::FindTarget(TFLOAT a_fRange, TFLOAT a_fMinDot, TFLOAT a_fAngle)
{
    m_pTarget = TNULL;
    // Along the ground it stands on.
    const TVector4 &rcNormal = GetMotor()->IsOnGround(g_fNearGround) ? GetMotor()->m_vGroundNormal : TVector4::VEC_NEGY;
    TPlane oGround(rcNormal, GetBasePosition());
    TVector4 vDirection = TVector4::VEC_ZERO;
    if (HasStick(this) == TTRUE) {
        GetStickDirection(vDirection);
    } else {
        vDirection = (const TVector4 &)GetTransform().m_f31;
        vDirection.w = 1.0f;
    }
    TVector4 vForward = oGround.ProjectPoint(vDirection);
    vForward.Normalise();
    TVector4 vFrom = GetPosition() - vForward * m_fEntityRadius;

    TUINT32 uiCount;
    ATargetFilter oFilter;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vFrom, a_fRange, &uiCount, &oFilter, TTRUE, 500, 0, TTRUE);
    if (!uiCount)
        return;
    TFLOAT fBest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (pEntity->m_iEntityID == m_iEntityID)
            continue;
        if (pEntity->IsA(&ACharEntity::ms_oClass) && ((ACharEntity *)pEntity)->IsDead())
            continue;
        TVector4 vTo = pEntity->GetPosition() - vFrom;
        TFLOAT fDistance = vTo.Magnitude();
        vTo.NormaliseXZ();
        if (fDistance > a_fRange)
            continue;
        TFLOAT fDot = TVector4::DotProduct3(vDirection, vTo);
        if (fDot < a_fMinDot)
            continue;
        TFLOAT fBottom = pEntity->GetPosition().y;
        TFLOAT fTop = fBottom - pEntity->GetHalfSize().y * 2.0f;
        TVector4 vAlong = oGround.ProjectPoint(pEntity->GetPosition()) - GetBasePosition();
        TVector4 vAxis;
        vAxis.CrossProduct(TVector4::VEC_NEGY, vAlong);
        vAxis.Normalise();
        TFLOAT fHeight = TMath::Abs(TVector4::RotateAboutAxis(vAlong, vAxis, a_fAngle).y);
        TFLOAT fLowest = GetBasePosition().y + fHeight;
        TFLOAT fHighest = GetBasePosition().y - fHeight;
        if (fTop > fLowest || fBottom < fHighest)
            continue;
        fDot = (fDot - a_fMinDot) / (1.0f - a_fMinDot);
        fDot = TMath::Max(fDot, 0.00001f);
        TFLOAT fScore = fDistance / fDot;
        switch (pEntity->GetTargettingPriority()) {
        case PRIORITY_Low:
            fScore *= 2.0f;
            break;
        case PRIORITY_Normal:
            break;
        case PRIORITY_High:
            fScore *= 0.5f;
            break;
        }
        if (fScore < fBest) {
            m_pTarget = pEntity;
            fBest = fScore;
        }
    }
}

TVector4 APlayerEntity::GetAttackDirection()
{
    TVector4 vDirection = TVector4::VEC_ZERO;
    if (m_pTarget) {
        vDirection = m_pTarget->GetPosition() - GetPosition();
        vDirection.Normalise();
    } else if (HasStick(this) == TTRUE) {
        GetStickDirection(vDirection);
    } else if (GetBehaviour()->GetSelectedEnemy()) {
        vDirection = GetBehaviour()->GetSelectedEnemy()->GetPosition() - GetPosition();
        vDirection.Normalise();
    } else {
        vDirection = (const TVector4 &)GetTransform().m_f31;
        vDirection.w = 1.0f;
    }
    vDirection.NormaliseXZ();
    return vDirection;
}

TVector4 APlayerEntity::GetAimDirection()
{
    TVector4 vDirection = TVector4::VEC_ZERO;
    if (m_pTarget) {
        vDirection = m_pTarget->GetBasePosition() - GetBasePosition();
        vDirection.Normalise();
    } else {
        if (HasStick(this) == TTRUE) {
            GetStickDirection(vDirection);
        } else {
            vDirection = GetMotor()->m_vFacing;
            vDirection.w = 1.0f;
        }
        // Along the ground.
        TVector4 vNormal = GetMotor()->IsOnGround(g_fNearGround) ? GetMotor()->m_vGroundNormal : TVector4::VEC_NEGY;
        TVector4 vSide;
        vSide.CrossProduct(vDirection, vNormal);
        vDirection.CrossProduct(vNormal, vSide);
        vDirection.Normalise();
    }
    return vDirection;
}

TBOOL APlayerEntity::CanHit(ABaseEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || a_pEntity->IsFlagged(AEntityFlags::FLAG_Boss) || (a_pEntity->GetFlags() & AEntityFlags::FLAG_Player))
        bResult = TTRUE;
    return bResult;
}

void APlayerEntity::FindUsable()
{
    m_pUsable = TNULL;
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Query(GetPosition(), ms_pData->m_fUseRange, &uiCount, &AUsableFilter(), TTRUE, 500, 0, TTRUE);
    if (!uiCount)
        return;
    TFLOAT fBest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        TVector4 vTo = pEntity->GetPosition() - GetPosition();
        TFLOAT fDistance = vTo.NormaliseMag();
        if (pEntity->IsFlagged(AEntityFlags::FLAG_Water)) {
            if (!TCollision::AABBvsOBB(GetBasePosition(), GetHalfSize(), pEntity->GetBasePosition(), pEntity->GetTransform(), pEntity->GetHalfSize()))
                continue;
            fDistance = 0.0f;
        } else if (fDistance > pEntity->GetInteractionRadius()) {
            continue;
        }
        TFLOAT fDot = (TVector4::DotProduct3((const TVector4 &)GetTransform().m_f31, vTo) + 1.0f) * 0.5f;
        fDot = TMath::Max(fDot, 0.0001f);
        fDistance /= fDot;
        switch (pEntity->GetInteractionPriority()) {
        case PRIORITY_Low:
            fDistance *= 2.0f;
            break;
        case PRIORITY_Normal:
            break;
        case PRIORITY_High:
            fDistance *= 0.5f;
            break;
        }
        if (fDistance < fBest) {
            fBest = fDistance;
            m_pUsable = pEntity;
            if (fBest <= 0.0f)
                break;
        }
    }
}

void APlayerEntity::UpdateButtons()
{
    if (!m_bHuman)
        return;
    if ((m_uiButtons & BUTTON_Jump) && !AInputManager2::ms_pSingleton->GetButtonDown(ACTION_Jump, m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Jump;
    if ((m_uiButtons & BUTTON_Attack) && !AInputManager2::ms_pSingleton->GetButtonDown(GetAttackAction(), m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Attack;
    if ((m_uiButtons & BUTTON_Special) && !AInputManager2::ms_pSingleton->GetButtonDown(GetSpecialAction(), m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Special;
    if ((m_uiButtons & BUTTON_Use) && !AInputManager2::ms_pSingleton->GetButtonDown(ACTION_Use, m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Use;
    if ((m_uiButtons & BUTTON_Swap) && !AInputManager2::ms_pSingleton->GetButtonDown(ACTION_Swap, m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Swap;
}

void APlayerEntity::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection)
{
    if (!IsClimbState(m_iEntityState)) {
        ACharEntity::ApplyRecoil(a_iRecoil, a_rcDirection);
        return;
    }
    // Off the wall.
    GetMotor()->SetFacing(m_vClimbNormal * -1.0f);
    TFLOAT fForce = ms_pEntityData->m_aRecoils[2].m_fForce;
    TFLOAT fDrag = ms_pEntityData->m_aRecoils[2].m_fDrag;
    TFLOAT fLift = ms_pEntityData->m_aRecoils[2].m_fLift;
    TFLOAT fTime = ms_pEntityData->m_aRecoils[2].m_fTime;
    TVector4 vVelocity = m_vClimbNormal;
    vVelocity.Multiply(fForce * GetRecoilFactor() + ms_pData->m_fWallJumpSpeed);
    vVelocity.y = -fLift * GetRecoilFactor();
    GetMotor()->Launch(vVelocity, fTime, fDrag, TFALSE);
    OnRecoil(RECOIL_KnockUp);
}

void APlayerEntity::OnRecoil(TINT a_iRecoil)
{
    const States *pStates = GetStates();
    switch (a_iRecoil) {
    case RECOIL_None:
        break;
    case RECOIL_1:
        Vibrate(1);
        SetState(pStates->m_iRecoil1);
        break;
    case RECOIL_2:
        Vibrate(4);
        SetState(pStates->m_iRecoil2);
        break;
    case RECOIL_3:
        Vibrate(7);
        SetState(pStates->m_iRecoil3);
        break;
    case RECOIL_KnockUp:
        Vibrate(5);
        SetState(pStates->m_iKnockUp);
        break;
    case RECOIL_BlownUp:
        Vibrate(8);
        SetState(pStates->m_iBlownUp);
        break;
    }
}

TBOOL APlayerEntity::UpdateKnock(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    TINT iState = m_iEntityState;
    if (iState == pStates->m_iKnockLand || iState == pStates->m_iBlownLand) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(m_iEntityState)) {
            if (m_bHuman == TTRUE && m_pEntry->m_iHealth <= 0)
                SetState(pStates->m_iDead);
            else if (iState == pStates->m_iKnockLand)
                SetState(pStates->m_iKnockGetUp);
            else
                SetState(pStates->m_iBlownGetUp);
        }
    } else if (iState == pStates->m_iKnockGetUp || iState == pStates->m_iBlownGetUp) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(m_iEntityState)) {
            SetState(GetMoveState());
            return TTRUE;
        }
    } else if (iState == pStates->m_iRecoil1 || iState == pStates->m_iRecoil2 || iState == pStates->m_iRecoil3) {
        if (HasStateTimedOut() == TTRUE) {
            if (m_bHuman == TTRUE && m_pEntry->m_iHealth <= 0) {
                SetState(pStates->m_iDie);
            } else {
                SetState(GetMoveState());
                return TTRUE;
            }
        }
    } else if (iState == pStates->m_iKnockUp) {
        if (GetMotor()->IsOnGround(g_fLanded) == TTRUE && GetMotor()->GetVelocity().y >= -0.001f)
            SetState(pStates->m_iKnockLand);
    } else if (iState == pStates->m_iBlownUp) {
        if (GetMotor()->IsOnGround(g_fLanded) == TTRUE && GetMotor()->GetVelocity().y >= -0.001f)
            SetState(pStates->m_iBlownLand);
    } else {
        return TTRUE;
    }
    return TFALSE;
}

void APlayerEntity::UpdateDeath(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (pStates->m_iDie == m_iEntityState) {
        if (HasStateTimedOut() == TTRUE)
            SetState(pStates->m_iDead);
    } else if (pStates->m_iDead == m_iEntityState) {
        if (APlayerManager::ms_pSingleton->m_bAllDead == TTRUE) {
            SetState(pStates->m_iAllDead);
        } else if (HasStateTimedOut() == TTRUE) {
            m_pEntry->Refill();
            SetState(pStates->m_iRevive);
        }
    } else if (pStates->m_iRevive == m_iEntityState) {
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
    } else if (pStates->m_iRestart == m_iEntityState) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(pStates->m_iRestart))
            SetState(GetMoveState());
    }
}

void APlayerEntity::GetStickDirection(TVector4 &a_rvDirection)
{
    if (!m_bHuman)
        return;
    TVector2 vStick;
    AInputManager2::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
    TVector3 vForward = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD).AsVector3();
    TVector3 vRight = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_RIGHT).AsVector3();
    vRight.y = 0.0f;
    vForward.y = 0.0f;
    vForward.Normalize();
    vRight.Normalize();
    a_rvDirection.x += vRight.x * vStick.x;
    a_rvDirection.z += vRight.z * vStick.x;
    a_rvDirection.x += vForward.x * vStick.y;
    a_rvDirection.z += vForward.z * vStick.y;
    a_rvDirection.NormaliseXZ();
}

void APlayerEntity::SetPosition(const TVector4 &a_rcPosition)
{
    if (IsClimbState(m_iEntityState) == TTRUE && m_iEntityState != GetClimbStates()->m_iClimbDown && m_iEntityState != GetClimbStates()->m_iClimbOff) {
        // Not away from the wall.
        TVector4 vMove = a_rcPosition - GetPosition();
        vMove.Normalise();
        if (TMath::Abs(vMove.DotProduct3(m_vClimbNormal)) > 0.01f)
            return;
    }
    ACharEntity::SetPosition(a_rcPosition);
}

TBOOL APlayerEntity::CanSwap()
{
    if (GetBehaviour()->IsEnabled())
        return TFALSE;
    if (APlayerManager::ms_pSingleton->IsAnyPlayerCelebrating())
        return TFALSE;
    if (IsMoveState(m_iEntityState))
        return TTRUE;
    if (CanSwapFromState(m_iEntityState))
        return TTRUE;
    return TFALSE;
}

void APlayerEntity::UpdateSwap(TFLOAT a_fDeltaTime)
{
    if (IsSwapPressed(this) == TTRUE && CanSwap() == TTRUE) {
        m_uiButtons |= BUTTON_Swap;
        APlayerEntity *pOther = FindOtherCharacter();
        if (pOther)
            APlayerManager::ms_pSingleton->ChangeCharacter(this, pOther);
    }
}

APlayerEntity *APlayerEntity::FindOtherCharacter()
{
    TFLOAT fRange = ms_pData->m_fSwapRange;
    TFLOAT fDistanceWeight = ms_pData->m_fSwapDistanceWeight;
    APlayerFilter oFilter(this);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), fRange, &uiCount, &oFilter, TTRUE, 500, 0, TTRUE);
    if (!uiCount)
        return TNULL;
    APlayerEntity *pBest = TNULL;
    TFLOAT fBest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
        if (pPlayer->m_bHuman == TTRUE || ((APlayerBehaviour *)pPlayer->GetBehaviour())->m_eForced == APlayerBehaviour::FORCED_Celebrate)
            continue;
        TVector4 vTo = pPlayer->GetPosition() - GetPosition();
        TFLOAT fDistance = vTo.NormaliseMag();
        TFLOAT fScore = fDistance * fDistanceWeight +
                        ((const TVector4 &)GetTransform().m_f31).GetAngleBetweenVector(vTo) * (1.0f - fDistanceWeight);
        if (fScore < fBest) {
            pBest = pPlayer;
            fBest = fDistance;
        }
    }
    return pBest;
}

void APlayerEntity::StartStatesForTask(TINT a_eTask)
{
    switch (a_eTask) {
    case APlayerSchedule::TASK_Cower:
        InitCowerState();
        break;
    case APlayerSchedule::TASK_InteractLever:
        InitUseState();
        break;
    case APlayerSchedule::TASK_Hint:
        InitHintState();
        break;
    case APlayerSchedule::TASK_Celebrate:
        InitCelebrateState();
        break;
    case APlayerSchedule::TASK_CelebrateWait:
        InitIdleState();
        break;
    case APlayerSchedule::TASK_WalkToHint:
    case APlayerSchedule::TASK_GoToHint:
        InitMoveState();
        break;
    case APlayerSchedule::TASK_GoToRun:
    case APlayerSchedule::TASK_AvoidPlayer:
        SetState(GetStates()->m_iRun);
        break;
    case APlayerSchedule::TASK_GoToWalk:
        SetState(GetStates()->m_iWalk);
        break;
    }
    ACharEntity::StartStatesForTask(a_eTask);
}

TBOOL APlayerEntity::UpdateTrapped(TFLOAT a_fDeltaTime)
{
    if (!IsTrapped())
        return TFALSE;
    if (m_bHuman)
        UpdateButtons();
    if (m_fTrapTime > 0.0f) {
        m_fTrapTime -= a_fDeltaTime;
        if (IsStruggling()) {
            m_fTrapTime -= a_fDeltaTime * 2.0f;
            if (m_oSmallLeavesFX.IsFinished())
                m_oSmallLeavesFX.TriggerEffect(GetTransform());
        }
        if (m_fTrapTime < 0.0f)
            SetTrapped(TFALSE);
    }
    return TTRUE;
}

void APlayerEntity::SetTrapped(TBOOL a_bTrapped)
{
    m_bTrapped = a_bTrapped;
    if (a_bTrapped)
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
    if (!m_oTrapFX.IsFinished()) {
        m_oLargeLeavesFX.TriggerEffect(GetTransform());
        m_oTrapFX.StopInstant();
    }
}

void APlayerEntity::SetTrapped(TBOOL a_bTrapped, TFLOAT a_fTime)
{
    m_fTrapTime = a_fTime;
    SetTrapped(a_bTrapped);
    if (a_bTrapped && m_oTrapFX.IsFinished())
        m_oTrapFX.TriggerEffect(GetTransform());
}

TBOOL APlayerEntity::IsPlayedOrFloating()
{
    if (!m_bHuman)
        return IsFloatState(m_iEntityState) != TFALSE;
    return TTRUE;
}

TBOOL APlayerEntity::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case APlayerSchedule::TASK_Cower:
        return UpdateCowerState();
    case APlayerSchedule::TASK_InteractLever:
        return UpdateUseState();
    case APlayerSchedule::TASK_Celebrate:
        return UpdateCelebrateState();
    case APlayerSchedule::TASK_CelebrateWait:
        return UpdateIdleState(a_fDeltaTime);
    case APlayerSchedule::TASK_WalkToHint:
    case APlayerSchedule::TASK_GoToRun:
    case APlayerSchedule::TASK_GoToWalk:
    case APlayerSchedule::TASK_GoToHint:
    case APlayerSchedule::TASK_AvoidPlayer:
        return UpdateMoveState(a_fDeltaTime);
    case APlayerSchedule::TASK_Hint:
        return UpdateHintState(a_fDeltaTime);
    default:
        return ACharEntity::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void APlayerEntity::HandleTaskFailed(TINT a_eTask)
{
    if (IsClimbState(m_iEntityState))
        SetState(GetClimbStates()->m_iIdle);
    else
        ACharEntity::HandleTaskFailed(a_eTask);
}

void APlayerEntity::HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone)
{
    const States *pStates = GetStates();
    TINT iState = m_iEntityState;
    if (IsClimbState(iState)) {
        SetState(GetClimbStates()->m_iIdle);
    } else if (pStates->m_iJumpFall == iState || pStates->m_iRunJumpFall == iState || pStates->m_iDoubleJumpFall == iState ||
               pStates->m_iRunDoubleJumpFall == iState) {
        SetState(iState + 1);
    } else {
        ACharEntity::HandleTaskFinished(a_eTask, a_bScheduleDone);
    }
}

void APlayerEntity::InitIdleState()
{
    SetState(HasPlayerFlag(FLAG_InQuicksand) ? GetStates()->m_iQuicksandIdle : GetStates()->m_iIdle);
}

void APlayerEntity::InitMoveState()
{
    const States *pStates = GetStates();
    if (GetPathfinding()->GetNavigator()->GetMoveType() == 1) {
        GetMotor()->m_fSpeed = ms_pData->m_fRunSpeed;
        if (CanDoubleJump())
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunDoubleJump : pStates->m_iDoubleJump);
        else
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunJump : pStates->m_iJump);
    } else if (GetPathfinding()->GetNavigator()->GetMoveType() == 3 || IsClimbState(m_iEntityState)) {
        SetState(GetClimbStates()->m_iIdle);
    } else {
        GetMotor()->m_fSpeed = HasZoneFlag(ZONEFLAG_Walk) ? ms_pData->m_fWalkSpeed : ms_pData->m_fRunSpeed;
        SetState(HasPlayerFlag(FLAG_InQuicksand) ? pStates->m_iQuicksandWalk : pStates->m_iRun);
    }
}

TBOOL APlayerEntity::UpdateMoveState(TFLOAT a_fDeltaTime)
{
    if (GetPathfinding()->GetNavigator()->GetMoveType() != 1 || GetPathfinding()->GetNavigator()->GetMoveType() != 3) {
        if (HasZoneFlag(ZONEFLAG_Walk))
            GetMotor()->m_fSpeed = ms_pData->m_fWalkSpeed;
        else if (GetMotor()->m_fSpeed < ms_pData->m_fRunSpeed)
            GetMotor()->m_fSpeed = ms_pData->m_fRunSpeed;
        SetState(HasPlayerFlag(FLAG_InQuicksand) ? GetStates()->m_iQuicksandWalk : GetStates()->m_iRun);
    }
    return TFALSE;
}

void APlayerEntity::InitAttackState()
{
    if (GetBehaviour()->GetSelectedEnemy()) {
        m_uiPlayerFlags |= FLAG_Attacking;
        m_iAttackState = GetFirstAttackState();
        m_pTarget = GetBehaviour()->GetSelectedEnemy();
        m_iNumAttacks = 1;
        SetState(m_iAttackState);
    }
}

TBOOL APlayerEntity::UpdateAttackState(TFLOAT a_fDeltaTime) { return !IsComboState(m_iEntityState); }

void APlayerEntity::InitCelebrateState() { SetState(GetStates()->m_iCelebrate); }

TBOOL APlayerEntity::UpdateCelebrateState() { return HasStateFinished(); }

TBOOL APlayerEntity::IsStruggling()
{
    if (!m_bHuman)
        return ARandom::ms_pSingleton->m_oRandom.GetFloat() <= 0.01f;
    TVector2 vLastStick = m_vLastStick;
    AInputManager2::ms_pSingleton->GetStick(&m_vLastStick, m_pEntry->GetController());
    if (IsJumpPressed(this))
        m_uiButtons |= BUTTON_Jump;
    else if (IsSpecialPressed(this))
        m_uiButtons |= BUTTON_Special;
    else if (IsAttackPressed(this))
        m_uiButtons |= BUTTON_Attack;
    else if (IsUsePressed(this))
        m_uiButtons |= BUTTON_Use;
    else if (IsSwapPressed(this))
        m_uiButtons |= BUTTON_Swap;
    else
        return m_vLastStick.DistanceSq(vLastStick) > 0.001f;
    return TTRUE;
}

TINT APlayerEntity::Attack(TFLOAT a_fAngle, TINT a_iMessage, TINT a_iAttackType, TFLOAT a_fMinDot, TFLOAT a_fRadius, TFLOAT a_fHeight,
                           TINT a_iDamage, TINT a_iRecoil)
{
    TINT iHits = ACharEntity::CheckMeleeCollision(a_fAngle, a_iMessage, a_iAttackType, a_fMinDot, a_fRadius, a_fHeight, 0.0f, a_iDamage, a_iRecoil);
    if (iHits > 0)
        m_uiPlayerFlags |= FLAG_HasHit;
    else
        m_uiPlayerFlags &= ~FLAG_HasHit;
    return iHits;
}

void APlayerEntity::UpdateFidget(TFLOAT a_fDeltaTime)
{
    if (!GetNumFidgets())
        return;
    TINT iIdle = GetStates()->m_iIdle;
    if (IsFidgetState(m_iEntityState) == TTRUE) {
        if (m_fStateTime > m_fStateLength)
            SetState(iIdle);
    } else if (m_iEntityState == iIdle && m_fStateTime > m_fFidgetTime) {
        TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
        m_fFidgetTime = rRandom.GetFloatMinMax(ms_pData->m_fMinFidgetTime, ms_pData->m_fMaxFidgetTime);
        TINT iFidget = rRandom.GetInt(GetNumFidgets());
        TINT iState = GetFidgetState(iFidget);
        SetState(iState);
        m_fStateLength = GetPoseController()->GetPoseLength(iState);
    }
}

TBOOL APlayerEntity::IsPoundState(TINT a_iState)
{
    const States *pStates = GetStates();
    TBOOL bResult = TFALSE;
    if (pStates->m_iPound == a_iState || pStates->m_iPoundFall == a_iState || pStates->m_iPoundLand == a_iState)
        bResult = TTRUE;
    return bResult;
}

TBOOL APlayerEntity::CanPound()
{
    return IsJumpState(m_iEntityState) == TTRUE && !GetMotor()->IsOnGround(g_fOnGroundTime) &&
           TMath::Abs(GetMotor()->GetVelocity().y) < ms_pData->m_fPoundMaxStartSpeed;
}

void APlayerEntity::UpdatePound(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (IsAttackPressed(this) == TTRUE && CanPound() == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        SetState(pStates->m_iPound);
    }
    if (pStates->m_iPound == m_iEntityState && HasStateTimedOut() == TTRUE)
        SetState(pStates->m_iPoundFall);

    if (pStates->m_iPoundFall == m_iEntityState) {
        if (GetMotor()->IsOnGround(g_fLanded) == TTRUE) {
            if (GetMotor()->m_iState == 2 && CanHit((ABaseEntity *)GetMotor()->m_pGroundObject)) {
                TVector4 vDirection = ((ABaseEntity *)GetMotor()->m_pGroundObject)->GetPosition() - GetPosition();
                vDirection.NormaliseXZ();
                AAttackMessage oMessage(AAttackMessage::ATTACK_Pound, GetPosition(), ms_pData->m_iPoundDamage, ms_pData->m_iPoundRecoil, vDirection, 0);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PlayerAttack, &oMessage);
                ((ABaseEntity *)GetMotor()->m_pGroundObject)->HandleEntityIO(this, oPacket);
                if (((ABaseEntity *)GetMotor()->m_pGroundObject)->IsFlagged(AEntityFlags::FLAG_Enemy) ||
                    (((ABaseEntity *)GetMotor()->m_pGroundObject)->GetFlags() & AEntityFlags::FLAG_Player)) {
                    // It bounces off.
                    vDirection.Negate3(vDirection);
                    TVector4 vVelocity = vDirection;
                    vVelocity *= ms_pData->m_fRunSpeed;
                    vVelocity.y = ms_pData->m_fPoundMaxFallSpeed;
                    GetMotor()->SetVelocity(vVelocity);
                    return;
                }
            }
            SetState(pStates->m_iPoundLand);
        }
    } else if (pStates->m_iPoundLand == m_iEntityState) {
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
    }
}

void APlayerEntity::InitUseState()
{
    TINT iState = GetStates()->m_iUse;
    SetState(iState);
    m_fStateLength = GetPoseController()->GetPoseLength(iState);
    m_pUsable->HandleEntityIO(this, AEntityIOPacket::ms_oTrigger);
}

void APlayerEntity::InitHintState()
{
    SetState(GetStates()->m_iIdle);
    m_uiPlayerFlags &= ~(FLAG_HintAnimation | FLAG_HintDone);
    m_fHintTime = 0.0f;
}

TBOOL APlayerEntity::UpdateHintState(TFLOAT a_fDeltaTime)
{
    AAIHint *pHint = ((APlayerBehaviour *)GetBehaviour())->m_pHint;
    if (!(pHint->m_uiFlags & AAIHint::Flag_ScheduleIdle) &&
        ((pHint->m_uiFlags & AAIHint::Flag_RepeatAnimation) || !(m_uiPlayerFlags & FLAG_HintDone))) {
        m_fHintTime -= a_fDeltaTime;
        TModelAnimInterface *pAnimations = GetModelComponent()->m_pModelInstance->m_pAnimInterface;
        if (!(m_uiPlayerFlags & FLAG_HintAnimation)) {
            if (m_fHintTime <= 0.0f) {
                m_iHintAnimation = pAnimations->GetAnimID(pHint->GetAnimation());
                pAnimations->StopAllAnims(0.15f);
                if (m_iHintAnimation >= 0) {
                    pAnimations->AddAnim(m_iHintAnimation, 0.15f, 1.0f, 1.0f);
                    m_uiPlayerFlags |= FLAG_HintAnimation;
                } else {
                    pAnimations->SetInvalidPose();
                    m_fHintTime = 100.0f;
                }
            }
        } else if (!pAnimations->GetAnimation(m_iHintAnimation) || pAnimations->IsAnimationFinished(m_iHintAnimation)) {
            GetPoseController()->SetStateDirty();
            m_fHintTime = pHint->m_fRepeatDelay;
            m_uiPlayerFlags |= FLAG_HintDone;
            m_uiPlayerFlags &= ~FLAG_HintAnimation;
        }
    }
    return TFALSE;
}

TBOOL APlayerEntity::UpdateUseState()
{
    if (GetStates()->m_iUse == m_iEntityState) {
        if (m_fStateTime < m_fStateLength)
            return TFALSE;
        SetState(GetStates()->m_iIdle);
    }
    return TTRUE;
}

void APlayerEntity::Restart()
{
    AddLevelLoss();
    m_pEntry->Refill();
    SetState(GetStates()->m_iRestart);
}

void APlayerEntity::SetVisible(TBOOL a_bVisible)
{
    ACharEntity::SetVisible(a_bVisible);
    m_oShadow.SetVisible(a_bVisible);
}

TBOOL APlayerEntity::HasBlownUpEnemy(TFLOAT a_fAngle, TFLOAT a_fMinDot, TFLOAT a_fRange, TFLOAT a_fHeight)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), a_fRange, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    TVector4 vForward = (const TVector4 &)GetTransform().m_f31;
    vForward.RotateY(a_fAngle);
    TFLOAT fBottom = GetPosition().y;
    TFLOAT fTop = fBottom - a_fHeight;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (this == pEntity || !pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || !pEntity->GetCollisionObject())
            continue;
        if (!pEntity->GetCollisionObject()->IsInGroup(GetCollisionObject()->m_iGroups))
            continue;
        TVector4 vTo = pEntity->GetPosition() - GetPosition();
        if (vTo.MagnitudeXZ() - pEntity->m_fEntityRadius > a_fRange)
            continue;
        if (fBottom < pEntity->GetPosition().y - pEntity->GetHalfSize().y - pEntity->GetHalfSize().y || fTop > pEntity->GetPosition().y)
            continue;
        vTo.NormaliseXZ();
        if (TVector4::DotProductXZ(vForward, vTo) < a_fMinDot)
            continue;
        if (((AEnemy *)pEntity)->IsBlownUp() == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

void APlayerEntity::Lunge(TFLOAT a_fTime, TFLOAT a_fSpeed, TFLOAT a_fDrag)
{
    GetMotor()->Launch(GetAttackDirection() * a_fSpeed, a_fTime, a_fDrag, TTRUE);
}

void APlayerEntity::SetInDeathZone(TBOOL a_bInDeathZone)
{
    m_bInDeathZone = a_bInDeathZone;
    if (!a_bInDeathZone) {
        GetMotor()->ResetComponent();
        if (m_bHuman == TTRUE && m_pEntry->m_iHealth <= 0)
            SetState(GetStates()->m_iDead);
        else
            SetState(GetMoveState());
        GetPoseController()->m_bNoBlend = TTRUE;
        GetPoseController()->Tick(0.0166f);
        if (!IsFlagged(AEntityFlags::LOD_High))
            OnLODChanging(AEntityFlags::LOD_High);
        m_pFlags->m_uFlags &= ~AEntityFlags::LOD_Mask;
        m_pFlags->m_uFlags |= AEntityFlags::LOD_High | AEntityFlags::FLAG_LODDone;
        m_iCollisionMask = m_bHuman ? CollisionMask_Players : CollisionMask_Allies;
    } else {
        TVector4 vVelocity = GetMotor()->GetVelocity();
        vVelocity.y = vVelocity.y < 0.0f ? 0.0f : vVelocity.y;
        GetMotor()->SetVelocity(vVelocity);
        m_iCollisionMask = 0;
        if (m_pShell) {
            m_pShell->HandleEntityIO(this, AEntityIOPacket::ms_oKill);
            m_pShell = TNULL;
        }
        SetState(GetStates()->m_iIdle);
    }
}

void APlayerEntity::UpdateFloating(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (!GetMotor()->IsOnGround(g_fNearGround) && (HasPlayerFlag(FLAG_InWind) || HasPlayerFlag(FLAG_InBobbingWind)) == TTRUE && !IsRecoilState(m_iEntityState) &&
        !IsDeadState(m_iEntityState)) {
        TVector2 vTilt;
        vTilt.x = GetMotor()->GetVelocity().x / ms_pData->m_fRunSpeed * ms_pData->m_fWindTilt;
        vTilt.y = GetMotor()->GetVelocity().z / ms_pData->m_fRunSpeed * ms_pData->m_fWindTilt;
        TVector2 vChange = vTilt - m_vTilt;
        if (vChange.NormalizeMag() > ms_pData->m_fWindTiltSpeed * a_fDeltaTime)
            m_vTilt += vChange * ms_pData->m_fWindTiltSpeed * a_fDeltaTime;
        else
            m_vTilt = vTilt;
        if (HasPlayerFlag(FLAG_InBobbingWind))
            m_fBobTime += a_fDeltaTime;
        if (!IsFloatState(m_iEntityState) && GetMotor()->GetVelocity().y > g_fEpsilon)
            SetState(pStates->m_iFloat);
    } else if (m_iEntityState == pStates->m_iFloat) {
        SetState(pStates->m_iRunJumpFall);
    }
}

void APlayerEntity::UpdateShell(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    TINT iState = m_iEntityState;
    if (IsSpecialPressed(this) == TTRUE && (pStates->m_iShellRun == iState || pStates->m_iShellIdle == iState)) {
        m_uiButtons |= BUTTON_Special;
        TFLOAT fRange = AGameEventManager::ms_pSingleton->m_iLevel == 9 ? ms_pData->m_fLevel9SpecialRange : GetSpecialRange();
        FindTarget(fRange, GetSpecialMinDot(), GetSpecialAngle());
        SetState(pStates->m_iShellThrow);
    }
    if (iState == pStates->m_iShellPickUp) {
        if (HasStateTimedOut() == TTRUE)
            SetState(pStates->m_iShellReady);
    } else if (iState == pStates->m_iShellReady) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(iState))
            SetState(pStates->m_iShellIdle);
    } else if (iState == pStates->m_iShellThrow) {
        if (HasStateTimedOut() == TTRUE) {
            APickupableComponent::ThrowData oData(TTRUE, GetAimDirection());
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Throw, &oData);
            m_pShell->HandleEntityIO(this, oPacket);
            m_pShell = TNULL;
            SetState(pStates->m_iShellDrop);
        }
    } else if (iState == pStates->m_iShellDrop) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(iState))
            SetState(GetMoveState());
    }

    TINT iNewState = m_iEntityState;
    if (IsShellState(GetStates(), iNewState) == TTRUE) {
        // In its hand.
        TMatrix44 oHand;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oHand);
        TMatrix44 oShell;
        m_pShell->GetModelComponent()->m_pModelInstance->GetScaledBoneTransform(m_iShellNode, &oShell);
        oShell.Invert(oShell);
        TMatrix44 oMatrix = oHand * oShell * s_oRotateY180;
        m_pShell->SetPosition(oMatrix.GetTranslation());
        m_pShell->SetMatrix(oMatrix);
    }
}

void APlayerEntity::UpdateLost(TFLOAT a_fDeltaTime)
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
        m_fLostTime = 0.0f;
        return;
    }
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    if (!pPlayers->m_oPlayers.Size())
        return;
    APlayerEntity *pMain = pPlayers->GetPlayerAt(pPlayers->m_iMainPlayer)->m_pPlayer;
    if (m_bHuman) {
        if (this == pMain)
            return;
        if (m_fLostTime < ms_pData->m_fLostSoundTime && m_fLostTime + a_fDeltaTime >= ms_pData->m_fLostSoundTime)
            PlaySoundAtPosition(GetLostSound(), GetPosition(), -1, -1.0f);
        m_fLostTime += a_fDeltaTime;
        if (m_fLostTime > ms_pData->m_fLostTeleportTime && TeleportTo(pMain, TFALSE)) {
            if (m_pEntry->m_iHealth <= 0)
                m_pEntry->Refill();
            APlayerManager::ms_pSingleton->SwapPlayers();
        }
    } else {
        if (m_pSchedule->IsScheduleActive(APlayerSchedule::PLAYERSCHEDULE_AIHint) || m_bInDeathZone == TTRUE)
            return;
        m_fLostTime += a_fDeltaTime;
        if (m_fTeleportDelay > 0.0f) {
            m_fTeleportDelay -= a_fDeltaTime;
            if (m_fTeleportDelay > 0.0f)
                return;
        }
        if (m_fLostTime > ms_pData->m_fCompanionLostTime) {
            m_fTeleportDelay = ms_pData->m_fCompanionRetryTime;
            TeleportTo(pMain, TTRUE);
        }
    }
}

void APlayerEntity::MarkNearNodes()
{
    AAINetwork::ClosestNodes &rNodes = AAINetwork::ms_pSingleton->GetClosestNodes2(GetPosition(), 5, 2.0f, 0xFF);
    AAINetwork::ClosestNodes::Iterator it;
    AAINetwork::ClosestNodes::Iterator itEnd;
    itEnd = rNodes.End();
    for (it = rNodes.Begin(); it != itEnd; ++it)
        it.Get()->m_pNode->m_uiFlags |= 0x80;
}

TBOOL APlayerEntity::TeleportTo(APlayerEntity *a_pOther, TBOOL a_bOnGround)
{
    TVector4 vPosition;
    vPosition = a_pOther->GetPosition() + TVector4(-1.0f, -1.0f, -1.0f);
    AAINetwork::ClosestNodes &rNodes = AAINetwork::ms_pSingleton->GetClosestNodes2(a_pOther->GetPosition(), 5, 4.0f, 0xFF);
    AAINetwork::ClosestNodes::Iterator it;
    AAINetwork::ClosestNodes::Iterator itEnd;
    for (it = rNodes.Begin(), itEnd = rNodes.End(); it != itEnd; ++it) {
        if (TryTeleport(it.Get()->m_pNode->m_vPosition, a_bOnGround, TFALSE))
            return TTRUE;
    }
    if (!a_bOnGround) {
        // Around the other one.
        TVector4 vDirection = (const TVector4 &)a_pOther->GetTransform().m_f31;
        TFLOAT fStep = g_fTwoPi / (TFLOAT)ms_pData->m_iTeleportPlaces;
        for (TINT i = 0; i < ms_pData->m_iTeleportPlaces; i++) {
            vDirection = (const TVector4 &)a_pOther->GetTransform().m_f31;
            vDirection.RotateY(fStep * (TFLOAT)i);
            if (TryTeleport(a_pOther->GetPosition() + vDirection, a_bOnGround, TTRUE))
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL APlayerEntity::TryTeleport(const TVector4 &a_rcPosition, TBOOL a_bOnGround, TBOOL a_bFindGround)
{
    TVector4 vCenter = a_rcPosition;
    TFLOAT fHalfHeight = GetHalfSize().y;
    vCenter.y -= fHalfHeight;
    if (ACollisionManager2::GetSingleton()->CollideAABB(vCenter, GetHalfSize(), TNULL, TNULL, 2, m_iCollisionMask, 0x27))
        return TFALSE;
    TBOOL bOnWorld = TTRUE;
    if (a_bFindGround) {
        TFLOAT fDistance = fHalfHeight * 2.0f;
        ACollisionObject *pGround = ACollisionManager2::GetSingleton()->CollideRaySolidFast(vCenter, TVector4::VEC_POSY, fDistance, GetCollisionObject(), TNULL, 0,
                                                                         a_bOnGround ? 1 : 0x100, 4);
        if (!AGndMotorComponent::IsStandableCollisionObject(pGround, TVector4::VEC_ZERO))
            return TFALSE;
        vCenter.y += fDistance;
        bOnWorld = pGround->m_iType == 0;
    }
    SetState(GetStates()->m_iIdle);
    if (m_bHuman) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        pPlayers->GetPlayerAt(pPlayers->GetPlayerIndex(this))->HideIcon();
    }
    SetPosition(a_rcPosition);
    ResetMotor(bOnWorld);
    m_fLostTime = 0.0f;
    TParticleEffectManager *pEffects = TParticleSystem::GetSingleton()->GetEffectManager();
    TINT iEffect = pEffects->FindEffect("Chr_MagicPoof");
    if (iEffect >= 0) {
        TParticleEffectInstance *pEffect = pEffects->StartEffect(pEffects->GetEffect(iEffect));
        if (pEffect) {
            TMatrix44 oMatrix = TMatrix44::IDENTITY;
            oMatrix.SetTranslation(GetCollisionObject()->GetCenter());
            pEffect->SetTransform(oMatrix);
        }
    }
    return TTRUE;
}

void APlayerEntity::Teleport(const TVector4 &a_rcPosition)
{
    SetPosition(a_rcPosition);
    ResetMotor(TTRUE);
    if (!m_pEntry) {
        GetSchedule()->FinishCurrentTask();
        GetSchedule()->StartSchedule(BASESCHEDULE_Idle);
    } else if (IsClimbState(m_iEntityState) == TTRUE) {
        SetState(GetStates()->m_iIdle);
    }
}

const TVector4 &APlayerEntity::GetFacing()
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    APlayer *pPlayer = pPlayers->GetPlayerAt(pPlayers->GetPlayerIndex(this));
    if (pPlayer && TVector4::VEC_ZERO.IsEqual(pPlayer->m_oTrail.m_vDirection) != TTRUE)
        return pPlayer->m_oTrail.m_vDirection;
    return GetMotor()->m_vFacing;
}

void APlayerEntity::StopMoving() { SetState(GetStates()->m_iIdle); }

TINT APlayerEntity::GetNumSpecials()
{
    TFLOAT fCost = GetSpecialCost();
    TFLOAT fNumber = 0.0f;
    if (fCost > 0.0f)
        fNumber = m_pEntry->m_fEnergy / fCost;
    return TMath::FloorToInt(fNumber);
}

TINT APlayerEntity::GetLostSound() { return 0x34; }

void APlayerEntity::Vibrate(TINT a_iKind)
{
    if (m_pEntry) {
        if (m_pEntry->GetController().IsValid() == TTRUE)
            AVibrationManager::ms_pSingleton->Play(m_pEntry->GetController().GetIndex(), a_iKind, APlayerManager::ms_pSingleton->GetPlayerIndex(this), 0, 0);
    }
}

TFLOAT APlayerEntity::GetSpeedFactor()
{
    TFLOAT fFactor = s_cvSpeedBoost.GetFloat();
    if (m_pEntry)
        fFactor *= m_pEntry->GetSpeedFactor();
    return fFactor;
}

void APlayerEntity::AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage)
{
    AAttackMessage *pMessage = (AAttackMessage *)a_pMessage;
    APlayer *pEntry = m_pEntry;
    if (pEntry) {
        pMessage->m_iDamage = (TUINT)((TFLOAT)(TUINT)pMessage->m_iDamage * pEntry->GetDamageFactor());
        pMessage->m_iDamageBoost = pEntry->HasDamageBoost();
    } else {
        pMessage->m_iDamage = 0;
    }
}

TINT APlayerEntity::GetAttackAction()
{
    TINT iAction = ACTION_Attack;
    if (m_pEntry)
        iAction = m_pEntry->m_iAttackAction;
    return iAction;
}

TINT APlayerEntity::GetSpecialAction()
{
    TINT iAction = ACTION_Special;
    if (m_pEntry)
        iAction = m_pEntry->m_iSpecialAction;
    return iAction;
}

TVector4 APlayerEntity::GetRecoilVelocity() { return m_vRecoilDirection * 1.7f; }

TFLOAT APlayerEntity::GetRecoilTime()
{
    switch (m_iRecoil) {
    case RECOIL_1:
        return ms_pData->m_fRecoilTime1;
    case RECOIL_2:
        return ms_pData->m_fRecoilTime2;
    case RECOIL_KnockUp:
        return ms_pData->m_fRecoilTime4;
    case RECOIL_3:
        return ms_pData->m_fRecoilTime3;
    case RECOIL_BlownUp:
        return ms_pData->m_fRecoilTime5;
    default:
        return 0.0f;
    }
}

void APlayerEntity::ResetMotor(TBOOL a_bSetRespawnPoint)
{
    GetMotor()->ResetComponent();
    GetPathfinding()->ResetComponent();
    if (a_bSetRespawnPoint)
        m_vRespawnPoint = GetPosition();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APlayerEntity_Stripped()
{
    return -1.0f;
}

inline TBOOL ANotClimbableFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    TBOOL bResult = TFALSE;
    if (!((a_pObject->m_iType == 1 || a_pObject->m_iType == 2) && a_pObject->GetOwner()->IsA(&APropClimbable::ms_oClass)))
        bResult = TTRUE;
    return bResult;
}

inline TBOOL AGroundFunctor::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) { return a_rcNormal.y > -g_fGroundCos; }

inline TBOOL ATargetFilter::Accept(ABaseEntity *a_pEntity) { return a_pEntity->IsTargetable(); }

inline TBOOL AUsableFilter::Accept(ABaseEntity *a_pEntity) { return a_pEntity->IsInteractable(); }

inline TBOOL APlayerFilter::Accept(ABaseEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (a_pEntity != m_pSelf && (a_pEntity->GetFlags() & AEntityFlags::FLAG_Player))
        bResult = TTRUE;
    return bResult;
}
