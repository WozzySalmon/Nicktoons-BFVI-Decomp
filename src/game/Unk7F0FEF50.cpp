// Unit 0x7F0FEF50-0x7F10C694: APlayerEntity (include/game/APlayerEntity.h).
#include <new>
#include "toshi/TTextureNames.h"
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
#include "game/APlayerSchedule.h"
#include "game/APropCatapult.h"
#include "game/APropClimbable.h"
#include "game/APropCrustyShell.h"
#include "game/ARandom.h"
#include "game/SoundFunctions.h"
#include "game/TUnk7F00C870.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F090D4C.h"
#include "game/TUnk7F0BE9A4.h"
#include "game/TUnk7F163804.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135530.h"
#include "game/TUnk8013558C.h"
#include "toshi/TMath.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TPlane.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TUnk7F18EDFC.h"

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue);              // sqrtf
extern "C" TFLOAT fn_7F1E7C20(TFLOAT a_fY, TFLOAT a_fX);     // atan2f
extern "C" TFLOAT fn_7F1E79F4(TFLOAT a_fValue);              // asinf
extern "C" TFLOAT fn_7F1E8E0C(TFLOAT a_fValue);              // sinf

extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");
extern const TFLOAT g_fMinSpeed __asm__("lbl_80136BA8");
extern const TFLOAT g_fMinSlope __asm__("lbl_80136C44");
extern const TFLOAT g_fPi __asm__("lbl_80136CAC");
extern const TFLOAT g_fHalfPi __asm__("lbl_80136CB0");
extern const TFLOAT g_fTwoPi __asm__("lbl_80136CB4");
extern const TFLOAT g_fMaxFloat __asm__("lbl_80136CD0");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

void Unk7F08C204();
TBOOL Unk7F163754(TINT a_iType);
TBOOL fn_7F0C1964(TUnk7F082750 *a_pObject, const TVector4 &a_rcNormal) __asm__("fn_7F0C1964");

// How it turns, from the settings: while it attacks, else, and in the wind.
extern ACharEntity::TurnSettings s_oAttackTurnSettings __asm__("lbl_8011F864");
extern ACharEntity::TurnSettings s_oTurnSettings __asm__("lbl_8011F850");
extern ACharEntity::TurnSettings s_oFloatTurnSettings __asm__("lbl_8011F878");

// What it can change to: another player character.
class APlayerFilter : public TUnk7F0C6D70Filter {
public:
    APlayerFilter(ABaseEntity *a_pSelf) : m_pSelf(a_pSelf) {}
    virtual TBOOL Accept(ABaseEntity *a_pEntity);

    ABaseEntity *m_pSelf; // 0x4
};

// What it can use.
class AUsableFilter : public TUnk7F0C6D70Filter {
public:
    virtual TBOOL Accept(ABaseEntity *a_pEntity);
};

// What it can attack.
class ATargetFilter : public TUnk7F0C6D70Filter {
public:
    virtual TBOOL Accept(ABaseEntity *a_pEntity);
};

// Finds ground that isn't too steep to stand on.
class AGroundFunctor : public ACollisionFunctor {
public:
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
};

// Doesn't hit what can be climbed.
class ANotClimbableFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(TUnk7F082750 *a_pObject);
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

static inline TBOOL HasStick(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_iUnk120)
        return TFALSE;
    TVector2 vStick;
    TUnk80135098::ms_pSingleton->GetStick(&vStick, a_pPlayer->m_pEntry->GetController());
    return vStick.MagnitudeSq() > g_fEpsilon;
}

// Has its player pushed the button (since it was used)?
static inline TBOOL IsJumpDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Jump) &&
        TUnk80135098::ms_pSingleton->IsActionDown(APlayerEntity::ACTION_Jump, a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsJumpPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_iUnk120)
        return TFALSE;
    return IsJumpDown(a_pPlayer);
}

static inline TBOOL IsAttackDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Attack) &&
        TUnk80135098::ms_pSingleton->IsActionDown(a_pPlayer->GetAttackAction(), a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsAttackPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_iUnk120)
        return TFALSE;
    return IsAttackDown(a_pPlayer);
}

static inline TBOOL IsSpecialDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Special) &&
        TUnk80135098::ms_pSingleton->IsActionDown(a_pPlayer->GetSpecialAction(), a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsSpecialPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_iUnk120)
        return TFALSE;
    return IsSpecialDown(a_pPlayer);
}

static inline TBOOL IsUseDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Use) &&
        TUnk80135098::ms_pSingleton->IsActionDown(APlayerEntity::ACTION_Use, a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsUsePressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_iUnk120)
        return TFALSE;
    return IsUseDown(a_pPlayer);
}

static inline TBOOL IsSwapDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Swap) &&
        TUnk80135098::ms_pSingleton->IsActionDown(APlayerEntity::ACTION_Swap, a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsSwapPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_iUnk120)
        return TFALSE;
    return IsSwapDown(a_pPlayer);
}

// Does the hit have a direction? If not, it throws away from where it was.
static inline TBOOL IsDirection(const TVector4 &a_rcVector) { return a_rcVector.IsNormalised(0.05f); }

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
    AddFlags(0x10);
    AddFlags(0x100);
    m_fFidgetTime = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(ms_pData->m_fUnkBC, ms_pData->m_fUnkC0);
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
    ms_pData = (TUnk80135580 *)ms_pPlayerTRB->GetSymbolAddress("Main");
    s_oAttackTurnSettings.m_fMinAngle = ms_pData->m_oUnk8C.m_fMinAngle;
    s_oAttackTurnSettings.m_fMaxTurnSpeed = ms_pData->m_oUnk8C.m_fMaxTurnSpeed;
    s_oAttackTurnSettings.m_fMinTurnSpeed = ms_pData->m_oUnk8C.m_fMinTurnSpeed;
    s_oAttackTurnSettings.m_fAcceleration = ms_pData->m_oUnk8C.m_fAcceleration;
    s_oAttackTurnSettings.m_fDeceleration = ms_pData->m_oUnk8C.m_fDeceleration;
    s_oTurnSettings.m_fMinAngle = ms_pData->m_oUnk78.m_fMinAngle;
    s_oTurnSettings.m_fMaxTurnSpeed = ms_pData->m_oUnk78.m_fMaxTurnSpeed;
    s_oTurnSettings.m_fMinTurnSpeed = ms_pData->m_oUnk78.m_fMinTurnSpeed;
    s_oTurnSettings.m_fAcceleration = ms_pData->m_oUnk78.m_fAcceleration;
    s_oTurnSettings.m_fDeceleration = ms_pData->m_oUnk78.m_fDeceleration;
    s_oFloatTurnSettings.m_fMinAngle = ms_pData->m_oUnkA0.m_fMinAngle;
    s_oFloatTurnSettings.m_fMaxTurnSpeed = ms_pData->m_oUnkA0.m_fMaxTurnSpeed;
    s_oFloatTurnSettings.m_fMinTurnSpeed = ms_pData->m_oUnkA0.m_fMinTurnSpeed;
    s_oFloatTurnSettings.m_fAcceleration = ms_pData->m_oUnkA0.m_fAcceleration;
    s_oFloatTurnSettings.m_fDeceleration = ms_pData->m_oUnkA0.m_fDeceleration;
}

void APlayerEntity::DeinitialiseStatic()
{
    ms_pData = TNULL;
    delete ms_pPlayerTRB;
    ms_pPlayerTRB = TNULL;
}

void APlayerEntity::OnDataLoad()
{
    GetMotor()->m_fTerminalVelocity = ms_pData->m_fUnk14;
    GetPathfinding()->m_fUnk28 = ms_pData->m_fUnk24;
    GetPathfinding();
}

void APlayerEntity::PostCreate()
{
    TVector4 vHalfSize(0.15f, 0.65f, 0.15f);
    m_fUnk68 = vHalfSize.Magnitude();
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
    m_iUnk60 = 1;
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
}

const ACharEntity::TurnSettings *APlayerEntity::GetTurnSettings()
{
    if (IsAttackState(m_iUnk0C) == TTRUE)
        return &s_oAttackTurnSettings;
    if (IsFloatState(m_iUnk0C))
        return &s_oFloatTurnSettings;
    return &s_oTurnSettings;
}

void APlayerEntity::SetPlayer(TUnk7F10E30CEntry *a_pEntry, TBOOL a_bUnk)
{
    m_pEntry = a_pEntry;
    m_pTarget = TNULL;
    if (!a_pEntry) {
        m_iUnk120 = TFALSE;
        m_uiButtons = 0;
        GetPathfinding()->m_bEnabled = TTRUE;
        GetPathfinding()->ResetComponent();
        GetBehaviour()->m_bEnabled = TTRUE;
        GetBehaviour()->ResetComponent();
        GetSchedule()->m_bEnabled = TTRUE;
        GetSchedule()->ResetComponent();
        m_iUnk60 = 1;
    } else {
        m_iUnk120 = TTRUE;
        m_eCurrentTask = TASK_Invalid;
        GetPathfinding()->m_bEnabled = TFALSE;
        GetBehaviour()->ResetComponent();
        GetBehaviour()->m_bEnabled = TFALSE;
        GetSchedule()->ResetComponent();
        GetSchedule()->m_bEnabled = TFALSE;
        m_iUnk60 = 0x100;
        StopMoved();
        SetState(GetMoveState());
        m_uiButtons |= BUTTON_Swap;
    }
    if (!a_pEntry)
        m_pFlags->m_uFlags |= 0x8;
    else
        m_pFlags->m_uFlags &= ~0x8;
}

void APlayerEntity::SetForced(TINT a_eForced)
{
    if (a_eForced != APlayerBehaviour::FORCED_None) {
        TUnk7F10E30CEntry *pEntry = m_pEntry;
        SetPlayer(TNULL, TFALSE);
        m_pEntry = pEntry;
        ((APlayerBehaviour *)GetBehaviour())->Unk7F166AFC(a_eForced);
        return;
    }
    if (!m_iUnk120 && m_pEntry)
        SetPlayer(m_pEntry, TFALSE);
}

void APlayerEntity::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iUnk0) {
    case 5:
        if (m_iUnk120 && IsCatapultState(m_iUnk0C))
            break;
    case 6:
    case 7: {
        if (!m_iUnk120 && Unk86())
            break;
        AAttackMessage *pMessage = (AAttackMessage *)a_rcPacket.m_pUnk4;
        if (CanBeHit(pMessage->m_eType) != TTRUE)
            break;
        if (a_rcPacket.m_iUnk0 == 6 && IsInCatapult())
            ((APropCatapult *)m_pUsable)->Release();
        if (!IsDirection(pMessage->m_vDirection)) {
            pMessage->m_vDirection = GetPosition() - pMessage->m_vPosition;
            pMessage->m_vDirection.NormaliseXZ();
        }
        TINT iRecoil;
        if (GetMotor()->IsOnGround(g_fOnGroundTime) == TTRUE) {
            iRecoil = pMessage->m_iRecoil;
            m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        } else {
            iRecoil = 4;
            if (CanDoubleJump())
                m_uiPlayerFlags |= FLAG_CanDoubleJump;
            else
                m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        }
        if (pMessage->m_eType == 0x15) {
            SetTrapped(TTRUE);
        } else if (pMessage->m_eType == 0x16) {
            SetTrapped(TFALSE);
        } else if (pMessage->m_eType == 0x25 && GetMotor()->IsOnGround(g_fOnGroundTime)) {
            m_fTrapTime = pMessage->m_vDirection.x;
            SetTrapped(TTRUE);
        } else {
            SetTrapped(TFALSE);
            if (m_iUnk120 == TTRUE)
                ApplyRecoil(iRecoil, pMessage->m_vDirection);
        }
        TINT iDamage = 2;
        if (pMessage->m_eType != 0xF)
            iDamage = pMessage->m_iDamage;
        if (m_iUnk120 == TTRUE && a_rcPacket.m_iUnk0 != 5)
            m_pEntry->TakeDamage(iDamage);
        break;
    }
    case 0x20: {
        if (!m_iUnk120 && Unk86())
            break;
        TUnk7F15AC88Hit *pHit = (TUnk7F15AC88Hit *)a_rcPacket.m_pUnk4;
        if (CanBeHit(0x25) != TTRUE)
            break;
        if (!IsDirection(pHit->m_vDirection)) {
            pHit->m_vDirection = GetPosition() - pHit->m_vPosition;
            pHit->m_vDirection.NormaliseXZ();
        }
        if (m_pShell) {
            APickupableComponent::ThrowData oData(TFALSE, TVector4::VEC_ZERO);
            AEntityIOPacket oPacket(24, &oData);
            m_pShell->HandleEntityIO(this, oPacket);
            m_pShell = TNULL;
        }
        TINT iRecoil;
        if (GetMotor()->IsOnGround(g_fOnGroundTime) == TTRUE) {
            iRecoil = pHit->m_iRecoil;
            m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        } else {
            iRecoil = 4;
            if (CanDoubleJump())
                m_uiPlayerFlags |= FLAG_CanDoubleJump;
            else
                m_uiPlayerFlags &= ~FLAG_CanDoubleJump;
        }
        if (GetMotor()->IsOnGround(g_fOnGroundTime)) {
            SetTrapped(TTRUE, pHit->m_fUnk30);
        } else {
            SetTrapped(TFALSE);
            if (m_iUnk120 == TTRUE)
                ApplyRecoil(iRecoil, pHit->m_vDirection);
        }
        if (m_iUnk120 == TTRUE)
            m_pEntry->TakeDamage(pHit->m_iDamage);
        break;
    }
    case 0xF:
        m_uiPlayerFlags |= FLAG_Bounced;
        if (CanBounce()) {
            if (GetMotor()->m_fCurrentSpeed > g_fMinSpeed)
                SetState(GetStates()->m_iRunBounce);
            else
                SetState(GetStates()->m_iBounce);
        }
        break;
    case 0x11:
        m_uiZoneFlags |= ZONEFLAG_Walk;
        break;
    case 0x12:
        m_uiZoneFlags |= ZONEFLAG_NoJump;
        break;
    case 0x14:
        switch (*(TINT *)a_rcPacket.m_pUnk4) {
        case 0:
            SetState(GetStates()->m_iCatapultFire);
            break;
        case 5:
            SetState(GetStates()->m_iCatapult);
            break;
        case 6: {
            TVector4 vPosition = (const TVector4 &)GetTransform().m_f31;
            vPosition.w = 1.0f;
            vPosition.NormaliseXZ();
            vPosition.Negate3();
            vPosition += GetPosition();
            FindFreePosition(vPosition);
            SetPosition(vPosition);
            SetState(GetStates()->m_iIdle);
            break;
        }
        }
        break;
    case 0x13:
        if (m_iUnk120) {
            SetForced(0);
            ((APlayerBehaviour *)GetBehaviour())->Unk7F166C7C(((const TVector4 *)a_rcPacket.m_pUnk4)[0], ((const TVector4 *)a_rcPacket.m_pUnk4)[1]);
        }
        break;
    case 0xE: {
        m_uiPlayerFlags |= FLAG_NoRespawnPoint;
        TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
        if (pPlayers->Unk7F10E2B8(pPlayers->m_iUnk50)->m_pPlayer == this && pPlayers->m_oUnk04.Size() == 2)
            pPlayers->Unk7F10EBF4();
        break;
    }
    case 0x1B:
        m_uiPlayerFlags |= FLAG_Wading;
        break;
    case 0x1F:
        m_uiPlayerFlags |= FLAG_AltIdle;
        break;
    case 0x1A:
        if (*(TINT *)a_rcPacket.m_pUnk4)
            m_uiPlayerFlags |= FLAG_InBobbingWind;
        else
            m_uiPlayerFlags |= FLAG_InWind;
        break;
    case 0x15: {
        const TINT *piPickup = (const TINT *)a_rcPacket.m_pUnk4;
        TINT iType = piPickup[0];
        switch (iType) {
        case 0xE:
            TUnk7F090D4C::ms_pSingleton->Unk7F090FCC(this, 1);
            if (m_pEntry)
                m_pEntry->AddHealth(piPickup[1]);
            break;
        case 0xF:
            TUnk7F090D4C::ms_pSingleton->Unk7F090FCC(this, 0);
            if (m_pEntry)
                m_pEntry->AddEnergy(piPickup[1]);
            break;
        case 0x10: {
            TFLOAT fTime = piPickup[1];
            TFLOAT fRest = fTime - (TFLOAT)((APickupSpeedBoost *)a_pCaller)->GetFadeTime();
            m_pEntry->StartSpeedBoost(fTime, fRest, ((APickupSpeedBoost *)a_pCaller)->GetFactor());
            break;
        }
        case 0x11: {
            TFLOAT fTime = piPickup[1];
            m_pEntry->StartDamageBoost(fTime, ((APickupDamageBoost *)a_pCaller)->GetFactor());
            break;
        }
        case 0x12:
            m_pEntry->StartInvulnerability(piPickup[1]);
            break;
        }
        TINT iCount = piPickup[1];
        APickupManager::ms_pSingleton->AddPickups(iType, TUnk8013558C::ms_pSingleton->Unk7F10EB48(this), iCount);
        break;
    }
    case 0x17: {
        m_pShell = a_pCaller;
        m_iShellNode = a_pCaller->GetModelComponent()->m_pModelInstance->GetNode("ch_shelllocator");
        SetState(GetStates()->m_iShellPickUp);
        TVector4 vDirection = m_pShell->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        GetMotor()->SetFacing(vDirection);
        break;
    }
    case 0x19: {
        APickupableComponent::ThrowData oData(TFALSE, TVector4::VEC_ZERO);
        AEntityIOPacket oPacket(25, &oData);
        m_pShell->HandleEntityIO(this, oPacket);
        m_pShell = TNULL;
        SetState(GetStates()->m_iShellDrop);
        break;
    }
    case 0x22:
        if (m_iUnk120 == TTRUE && CanUse() == TTRUE) {
            SetForced(3);
            TVector4 vDirection = TUnk80135134::ms_pSingleton->Unk7F029DBC()->GetMatrix().GetTranslation() - GetPosition();
            vDirection.NormaliseXZ();
            GetMotor()->SetFacing(vDirection);
        }
        break;
    }
    ACharEntity::HandleEntityIO(a_pCaller, a_rcPacket);
}

TBOOL APlayerEntity::CanBeHit(TINT a_iType)
{
    TINT iState = m_iUnk0C;
    if (IsRecoilState(iState) == TTRUE || IsDeadState(iState) == TTRUE)
        return TFALSE;
    iState = m_iUnk0C;
    if (IsShellState(GetStates(), iState) && m_pShell->IsA(&APropCrustyShell::ms_oClass) && Unk7F163754(a_iType))
        return TFALSE;
    return TTRUE;
}

void APlayerEntity::OnEnterState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (a_iState == pStates->m_iJump || a_iState == pStates->m_iRunJump) {
        TVector4 vVelocity = GetMotor()->GetVelocity();
        if (HasPlayerFlag(FLAG_Bounced))
            vVelocity.y = -ms_pData->m_fUnk24 - 4.0f;
        else
            vVelocity.y = m_fBounceSpeed - ms_pData->m_fUnk24;
        GetMotor()->SetVelocity(vVelocity);
    } else if (a_iState == pStates->m_iDoubleJump || a_iState == pStates->m_iRunDoubleJump) {
        TVector4 vVelocity = GetMotor()->GetVelocity();
        vVelocity.y = -ms_pData->m_fUnk28;
        GetMotor()->SetVelocity(vVelocity);
    } else if (a_iState == pStates->m_iBounce || a_iState == pStates->m_iRunBounce) {
        GetMotor()->Launch(TVector4(0.0f, -13.0f, 0.0f), 0.0f, 0.0f, TFALSE);
    } else if (a_iState == pStates->m_iCatapult || a_iState == pStates->m_iCatapultFire) {
        m_pMotor->m_bEnabled = TFALSE;
        m_pMotor->SetVelocity(TVector4::VEC_ZERO);
    } else if (IsClimbState(a_iState) == TTRUE) {
        GetMotor()->m_uiFlags |= 8;
        GetMotor()->m_fSpeed = ms_pData->m_fUnk20 * GetSpeedFactor();
        GetMotor()->SetCustomGravity(0.0f);
        GetMotor()->SetCustomTraction(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
        GetMotor()->SetCustomFriction(TVector4(200.0f, 200.0f, 200.0f, 1.0f));
        SetFlag10(TTRUE);
    } else if (a_iState == pStates->m_iPound) {
        GetMotor()->SetCustomGravity(0.0f);
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        GetMotor()->SetAcceleration(TVector4::VEC_ZERO);
    } else if (a_iState == pStates->m_iPoundFall) {
        GetMotor()->m_fTerminalVelocity = ms_pData->m_fUnkD0;
        GetMotor()->SetCustomGravity(ms_pData->m_fUnkC8);
    } else if (a_iState == pStates->m_iPoundLand) {
        Attack(0.0f, 5, 14, -1.0f, ms_pData->m_fUnkD4, 0.2f, 0, ms_pData->m_iUnkDC);
        TUnk80135134::ms_pSingleton->Unk7F029DBC()->Unk7F0296C0(2, ms_pData->m_fUnkE0, ms_pData->m_fUnkE4);
        Vibrate(8);
    } else if (IsFloatState(a_iState) == TTRUE) {
        GetMotor()->SetCustomFriction(*ms_pData->m_pvUnk5C);
        GetMotor()->SetCustomTraction(*ms_pData->m_pvUnk70);
        m_vTilt = TVector2::VEC_ZERO;
        m_fBobTime = 0.0f;
    } else if (a_iState == pStates->m_iUnkD0) {
        Vibrate(4);
    } else if (a_iState == pStates->m_iBounce || a_iState == pStates->m_iBounceFall || a_iState == pStates->m_iRunBounce ||
               a_iState == pStates->m_iRunBounceFall) {
        m_fBounceSpeed = 2.0f;
    } else if (a_iState == pStates->m_iDead) {
        TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
        if (pPlayers->m_oUnk04.Size() > 1 && pPlayers->Unk7F10E2B8(pPlayers->m_iUnk50) == m_pEntry)
            pPlayers->Unk7F10EBF4();
    }
    if (m_pShell && !IsAnyShellState(GetStates(), a_iState)) {
        APickupableComponent::ThrowData oData(TFALSE, TVector4::VEC_ZERO);
        AEntityIOPacket oPacket(24, &oData);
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
        GetMotor()->m_fSpeed = ms_pData->m_fUnk10 * GetSpeedFactor();
        GetMotor()->m_uiFlags &= ~1;
        GetMotor()->m_uiFlags &= ~2;
        GetMotor()->m_uiFlags &= ~4;
        GetMotor()->m_uiFlags &= ~8;
        SetFlag10(TFALSE);
    } else if (a_iState == pStates->m_iPound) {
        GetMotor()->m_uiFlags &= ~1;
    } else if (a_iState == pStates->m_iPoundFall) {
        GetMotor()->m_uiFlags &= ~1;
        GetMotor()->m_fTerminalVelocity = ms_pData->m_fUnk14;
    } else if (IsAttackState(m_iUnk0C) == TTRUE && m_pTarget) {
        TVector4 vDirection = m_pTarget->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        if (TVector4::DotProduct3(vDirection, GetMotor()->m_vFacing) > ms_pData->m_fUnkB4)
            GetMotor()->SetFacing(vDirection);
    } else if (a_iState == pStates->m_iRunStop) {
        m_fRunTime = 0.0f;
    } else if (IsFloatState(a_iState) == TTRUE) {
        GetMotor()->m_uiFlags &= ~4;
        GetMotor()->m_uiFlags &= ~2;
        m_pFlags->m_uFlags |= 0x8000;
    } else if (a_iState == pStates->m_iBounce || a_iState == pStates->m_iBounceFall || a_iState == pStates->m_iRunBounce ||
               a_iState == pStates->m_iRunBounceFall) {
        m_fBounceSpeed = 0.0f;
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
    if (TUnk80135134::ms_pSingleton->m_iUnk04 != TUnk80135134::CAMERA_Scripted)
        UpdateFacing(a_fDeltaTime);
    UpdateJumping(a_fDeltaTime);
    UpdateFidget(a_fDeltaTime);
    UpdateFloating(a_fDeltaTime);
    UpdateLost(a_fDeltaTime);
    UpdateAICombo(a_fDeltaTime);
    UpdateAttack(a_fDeltaTime);
    if (m_iUnk120) {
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
    m_uiPlayerFlags &= ~(FLAG_InWind | FLAG_InBobbingWind | FLAG_Wading | FLAG_AltIdle);

    TVector4 vOldPosition = GetPosition();
    ACharEntity::Tick(a_fDeltaTime);
    if (GetMotor()->m_iState == 2 && ((ABaseEntity *)GetMotor()->m_pGroundObject)->IsFlagged(0x100000))
        m_uiPlayerFlags |= FLAG_Bounced;
    else if (GetMotor()->m_pGroundObject || GetMotor()->m_iState == 1)
        m_uiPlayerFlags &= ~FLAG_Bounced;

    if (!HasPlayerFlag(FLAG_NoRespawnPoint) && !m_bInDeathZone && TVector4::DistanceSqXZ(m_vRespawnPoint, GetPosition()) > g_fEpsilon) {
        TUnk7F0BE9A4 *pMotor = GetMotor();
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
    if (IsFlagged(0x4))
        m_oShadow.Unk7F09037C(GetPosition(), GetCollisionObject(), IsFlagged(0x8000));
}

// The Euler angles of a rotation matrix.
static inline void GetEulerXYZ(const TMatrix44 &a_rcMatrix, TVector3 &a_rvEuler)
{
    TFLOAT fSin = a_rcMatrix.m_f31;
    if (fSin < -1.0f)
        fSin = -1.0f;
    if (fSin > 1.0f)
        fSin = 1.0f;
    TFLOAT fCos = fn_7F1E897C(1.0f - fSin * fSin);
    if (a_rcMatrix.m_f11 < 0.0f && a_rcMatrix.m_f33 < 0.0f)
        fCos = -fCos;
    if (fCos > 0.001f || fCos < -0.001f) {
        TFLOAT fInvCos = 1.0f / fCos;
        a_rvEuler.x = fn_7F1E7C20(a_rcMatrix.m_f32 * fInvCos, a_rcMatrix.m_f33 * fInvCos);
        a_rvEuler.y = fn_7F1E7C20(fSin, fCos);
        a_rvEuler.z = fn_7F1E7C20(a_rcMatrix.m_f21 * fInvCos, a_rcMatrix.m_f11 * fInvCos);
    } else {
        a_rvEuler.x = fn_7F1E7C20(-a_rcMatrix.m_f32, a_rcMatrix.m_f22);
        a_rvEuler.y = -fn_7F1E79F4(fSin);
        a_rvEuler.z = 0.0f;
    }
}

void APlayerEntity::PreRenderUpdate()
{
    ACharEntity::PreRenderUpdate();
    if (IsFloatState(m_iUnk0C) == TTRUE) {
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
            vOffset.y = ms_pData->m_fUnk60 * (fn_7F1E8E0C(m_fBobTime * ms_pData->m_fUnk64 - g_fHalfPi) * 0.5f + 0.5f);
        oMatrix.SetTranslation(GetPosition() + vOffset);
        GetModelComponent()->m_pModelInstance->SetMatrix(oMatrix);
    }
}

void APlayerEntity::UpdateCatapult(TFLOAT a_fDeltaTime)
{
    TVector2 vStick;
    if (!m_iUnk120)
        return;
    const States *pStates = GetStates();
    if (pStates->m_iCatapult == m_iUnk0C) {
        if (IsAttackPressed(this) == TTRUE) {
            m_uiButtons |= BUTTON_Attack;
            APropCatapult::UseData oUse(0);
            AEntityIOPacket oPacket(20, &oUse);
            m_pUsable->HandleEntityIO(this, oPacket);
        } else if (IsSpecialPressed(this) == TTRUE) {
            m_uiButtons |= BUTTON_Special;
            APropCatapult::UseData oUse(0);
            AEntityIOPacket oPacket(20, &oUse);
            m_pUsable->HandleEntityIO(this, oPacket);
        } else if (IsJumpPressed(this) == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            APropCatapult::UseData oUse(0);
            AEntityIOPacket oPacket(20, &oUse);
            m_pUsable->HandleEntityIO(this, oPacket);
        }
        TUnk80135098::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
        ((APropCatapult *)m_pUsable)->m_vStick = vStick;
    } else if (pStates->m_iCatapultFire == m_iUnk0C) {
        if (GetTimeInState() >= GetPoseController()->GetPoseLength(pStates->m_iCatapultFire))
            SetState(pStates->m_iCatapult);
        TUnk80135098::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
        ((APropCatapult *)m_pUsable)->m_vStick = vStick;
    }
}

void APlayerEntity::UpdateMovement(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (m_iUnk120) {
        if (HasStick(this) && CanMove() == TTRUE) {
            TVector4 vDirection = TVector4::VEC_ZERO;
            GetStickDirection(vDirection);
            TVector2 vStick;
            TUnk80135098::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
            TFLOAT fStick = vStick.Magnitude();
            if (!HasZoneFlag(ZONEFLAG_Walk) && fStick >= ms_pData->m_fUnk54) {
                GetMotor()->m_fSpeed = ms_pData->m_fUnk10 * GetSpeedFactor();
                if (IsMoveState(m_iUnk0C))
                    SetState(pStates->m_iRun);
                else if (pStates->m_iShellIdle == m_iUnk0C || pStates->m_iShellReady == m_iUnk0C)
                    SetState(pStates->m_iShellRun);
            } else {
                GetMotor()->m_fSpeed = ms_pData->m_fUnk18 * GetSpeedFactor();
                if (IsMoveState(m_iUnk0C)) {
                    if (HasPlayerFlag(FLAG_Wading))
                        SetState(pStates->m_iWade);
                    else
                        SetState(pStates->m_iWalk);
                } else if (pStates->m_iShellIdle == m_iUnk0C || pStates->m_iShellReady == m_iUnk0C) {
                    SetState(HasPlayerFlag(FLAG_Wading) ? pStates->m_iWade : pStates->m_iShellRun);
                }
            }
            vDirection *= ms_pData->m_fUnk34;
            GetMotor()->SetAcceleration(vDirection);
        } else if (m_iUnk0C == pStates->m_iWalk || m_iUnk0C == pStates->m_iRun) {
            if (m_fRunTime > ms_pData->m_fUnk50) {
                SetState(pStates->m_iRunStop);
            } else {
                m_fRunTime = 0.0f;
                SetState(HasPlayerFlag(FLAG_AltIdle) ? pStates->m_iAltIdle : pStates->m_iIdle);
            }
        } else if (m_iUnk0C == pStates->m_iShellRun) {
            m_fRunTime = 0.0f;
            SetState(pStates->m_iShellIdle);
        } else if (m_iUnk0C == pStates->m_iWade) {
            m_fRunTime = 0.0f;
            SetState(pStates->m_iWadeIdle);
        }

        if (m_iUnk0C == pStates->m_iRunStop) {
            if (GetTimeInState() > GetPoseController()->GetPoseLength(pStates->m_iRunStop))
                SetState(HasPlayerFlag(FLAG_AltIdle) ? pStates->m_iAltIdle : pStates->m_iIdle);
        } else if (GetMotor()->m_fCurrentSpeed > ms_pData->m_fUnk18 + 0.1f) {
            m_fRunTime += a_fDeltaTime;
        }
    } else if (pStates->m_iIdle == m_iUnk0C) {
        if (GetPathfinding()->GetNavigator()->IsMoving() || m_bMoved) {
            if (GetMotor()->m_fCurrentSpeed > ms_pData->m_fUnk18 + 0.1f || (m_bMoved && m_bMovedWalking == TTRUE)) {
                SetState(pStates->m_iRun);
            } else {
                TBOOL bWalking = GetMotor()->m_fCurrentSpeed > g_fMinSpeed && GetMotor()->m_fCurrentSpeed <= ms_pData->m_fUnk18;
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
    if (TUnk7F07DB04::GetSingleton()->Unk7F07CE90(fDistance, GetCollisionObject(), vOffset, a_rvPosition, vNormal) == TTRUE) {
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
        if (TUnk7F07DB04::GetSingleton()->Unk7F07CE90(fDistance, GetCollisionObject(), vTry, a_rvPosition, vNormal) == TTRUE) {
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
        if (TMath::Abs(a_pEntity->GetCollisionObject()->m_oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Unk7F299154(a_rcNormal)) > 0.9f) {
            if (a_pEntity->GetCollisionObject()->GetHalfSize().x < a_pEntity->GetCollisionObject()->GetHalfSize().z)
                return TTRUE;
        } else if (TMath::Abs(a_pEntity->GetCollisionObject()->m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD).Unk7F299154(a_rcNormal)) > 0.9f) {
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
        TUnk7F0C9FFC &rTouched = GetMotor()->m_oTouched;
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
            bOnGround = TUnk7F07DB04::GetSingleton()->Unk7F07C420(vStart, vHalfSize, TVector4::VEC_POSY, fDistance, vGroundNormal, 0.0f, fGroundStep,
                                                                  TNULL, &oFunctor, 2, -0xB1, 0x27) != TNULL;
        if (HasPlayerFlag(FLAG_AtWall) && !bOnGround) {
            TVector4 vNormal;
            TFLOAT fRange = GetCollisionObject()->GetHalfSize().y * 2.0f + 0.4f;
            TFLOAT fStep;
            TUnk7F082750 *pHit = TUnk7F07DB04::GetSingleton()->Unk7F07C420(GetCollisionObject()->GetCenter(), GetCollisionObject()->GetHalfSize(),
                                                                           TVector4::VEC_POSY, fRange, vNormal, 0.0f, fStep,
                                                                           GetCollisionObject(), TNULL, 0, -0xB1, 0x27);
            if (!pHit) {
                fRange = GetMotor()->m_fCurrentSpeed * a_fDeltaTime + 0.1f;
                TVector4 vBack = GetMotor()->GetVelocity();
                vBack.y = 0.0f;
                vBack.Divide(-vBack.Magnitude());
                TVector4 vBelow = GetCollisionObject()->GetCenter();
                vBelow.y += GetCollisionObject()->GetHalfSize().y * 2.0f + 0.4f;
                pHit = TUnk7F07DB04::GetSingleton()->Unk7F07C420(vBelow, GetCollisionObject()->GetHalfSize(), vBack, fRange, vNormal, 0.0f, fStep,
                                                                 GetCollisionObject(), TNULL, 0, -0xB1, 0x27);
                if (pHit && CanClimbOn((ABaseEntity *)pHit->GetOwner(), vNormal)) {
                    SetPosition(GetPosition() + vNormal * (0.1f - fRange));
                    m_vClimbNormal = vNormal;
                    m_pClimbable = (ABaseEntity *)pHit->GetOwner();
                    SetState(pStates->m_iClimbDown);
                    TVector4 vVelocity = TVector4::VEC_ZERO;
                    TFLOAT fTime = GetStateComponent()->GetStateLength(m_iUnk0C);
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

    if (IsClimbState(m_iUnk0C) == TTRUE && m_iUnk0C != pStates->m_iClimbOff && m_iUnk0C != pStates->m_iClimbDown &&
        m_iUnk0C != pStates->m_iLeapFall) {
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
            if (TUnk7F07DB04::GetSingleton()->Unk7F07C420(vPosition, vHalfSize, TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fStep,
                                                          GetCollisionObject(), TNULL, 0, m_iUnk60, 0x27))
                vPosition.y += fDistance - 0.02f + vHalfSize.y;
            else
                vPosition.y = fTop - 0.02f;
            if (CanOccupyPosition(vPosition) == TTRUE) {
                SetState(GetClimbStates()->m_iClimbOff);
                TVector4 vVelocity = TVector4::VEC_ZERO;
                TFLOAT fTime = GetStateComponent()->GetStateLength(m_iUnk0C);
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
        TINT iAxis = TMath::Abs(m_pClimbable->GetCollisionObject()->m_oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Unk7F299154(m_vClimbNormal)) >=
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
            vEnd = m_pClimbable->GetCollisionObject()->m_oMatrix.AsBasisVector4((BASISVECTOR)iAxis);
            if (GetSide(oPlane1, GetPosition()) <= 0.0f)
                vEnd.Negate3();
        }

        if (HasStick(this) == TTRUE) {
            TVector4 vMove = TVector4::VEC_ZERO;
            GetStickDirection(vMove);
            TVector4 vDirection = vMove;
            TFLOAT fLength = vDirection.NormaliseMag();
            TFLOAT fDot = vDirection.Unk7F299154(m_vClimbNormal);
            if (!GetMotor()->IsOnGround(g_fOnGroundTime) || fDot < 0.0f) {
                // Towards the wall is up.
                vMove -= m_vClimbNormal * fLength * fDot;
                if (!bAtTop || fDot > 0.0f) {
                    vMove.y = fLength * fDot;
                } else if (m_iUnk0C != pStates->m_iClimbOff) {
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
            vMove *= ms_pData->m_fUnk34;
            GetMotor()->SetAcceleration(vMove);
        }
    }

    if (IsClimbState(m_iUnk0C)) {
        const ClimbStates *pClimb = GetClimbStates();
        if (pClimb->m_iClimbDown == m_iUnk0C) {
            if (Unk7F0C21CC() == TTRUE)
                SetState(GetClimbState());
        } else if (pClimb->m_iClimbOff == m_iUnk0C) {
            if (Unk7F0C21CC() == TTRUE) {
                GetMotor()->m_uiFlags &= ~1;
                SetState(GetMoveState());
                TVector4 vVelocity = m_vClimbNormal;
                TFLOAT fTime = 0.166f;
                vVelocity.Negate3();
                vVelocity.Multiply(GetCollisionObject()->GetHalfSize().z * 2.0f / fTime);
                vVelocity.y = -1.0f;
                GetMotor()->Launch(vVelocity, fTime, 0.0f, TTRUE);
            }
        } else if (pClimb->m_iLeap == m_iUnk0C) {
            if (Unk7F0C21CC() == TTRUE)
                SetState(pStates->m_iLeapFall);
        } else if (pClimb->m_iLeapFall == m_iUnk0C) {
            if (Unk7F0C21CC() == TTRUE)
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
            if (IsClimbState(m_iUnk0C) == TTRUE) {
                TVector4 vDirection = TVector4::VEC_ZERO;
                GetStickDirection(vDirection);
                TFLOAT fDot = vDirection.Unk7F299154(m_vClimbNormal);
                if (HasStick(this) && fDot < -0.8f) {
                    // Up along the wall.
                    TFLOAT fTime = GetStateComponent()->GetStateLength(GetClimbStates()->m_iLeap);
                    TVector4 vVelocity = TVector4::VEC_ZERO;
                    TFLOAT fGravity = GetMotor()->GetGravity();
                    TFLOAT fHalfTime = fTime * 0.5f;
                    vVelocity.y = fGravity * fHalfTime - ms_pData->m_fUnk30 / fTime;
                    GetMotor()->Launch(vVelocity, fTime, GetMotor()->GetGravity(), TFALSE);
                    SetState(GetClimbStates()->m_iLeap);
                    return;
                }
                GetMotor()->SetFacing(m_vClimbNormal);
                GetMotor()->SetVelocity(m_vClimbNormal * ms_pData->m_fUnk2C);
            }
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunJump : pStates->m_iJump);
        } else if (CanDoubleJump() == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunDoubleJump : pStates->m_iDoubleJump);
        } else if (HasPlayerFlag(FLAG_Wading) == TTRUE) {
            m_uiButtons |= BUTTON_Jump;
            SetState(pStates->m_iWadeJump);
        }
    }

    TINT iState = m_iUnk0C;
    if (pStates->m_iJump == iState || pStates->m_iRunJump == iState || pStates->m_iDoubleJump == iState || pStates->m_iRunDoubleJump == iState ||
        pStates->m_iBounce == iState || pStates->m_iRunBounce == iState) {
        TFLOAT fTime = 0.04f / ms_pData->m_fUnk24;
        if (GetMotor()->GetVelocity().y >= -g_fEpsilon ||
            (m_fUnk6C - a_fDeltaTime > fTime && GetMotor()->IsOnGround(0.04f) == TTRUE)) {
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
        if (GetMotor()->IsOnGround(0.04f) == TTRUE) {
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
        if (Unk7F0C21CC() == TTRUE)
            SetState(GetMoveState());
    } else if (pStates->m_iJumpLand == iState || pStates->m_iDoubleJumpLand == iState) {
        if (Unk7F0C21CC() == TTRUE || GetMotor()->m_fCurrentSpeed > g_fMinSpeed)
            SetState(GetMoveState());
    } else if (pStates->m_iWadeJump == iState) {
        if (Unk7F0C21CC() == TTRUE)
            SetState(GetMoveState());
    } else if (!GetMotor()->IsOnGround(0.3f) && IsMoveState(iState) == TTRUE) {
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
    if (!m_iUnk120 && !HasPlayerFlag(FLAG_NextAttack) && CanGoOnAttacking() == TTRUE) {
        if (((APlayerBehaviour *)GetBehaviour())->Unk7F166F64())
            m_uiPlayerFlags |= FLAG_NextAttack;
        else
            m_uiPlayerFlags &= ~FLAG_NextAttack;
    }
}

void APlayerEntity::UpdateAttack(TFLOAT a_fDeltaTime)
{
    if ((HasPlayerFlag(FLAG_NextAttack) || IsAttackPressed(this) == TTRUE) && CanGoOnAttacking() == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        m_uiPlayerFlags &= ~(FLAG_Attacking | FLAG_NextAttack);
        if (!m_pTarget || (m_pTarget->IsA(&ACharEntity::ms_oClass) && ((ACharEntity *)m_pTarget)->IsDead()))
            FindTarget(GetTargetRange(), GetTargetMinDot(), GetTargetAngle());
        m_iAttackState = GetNextAttackState(m_iAttackState);
        m_uiNumAttacks++;
        SetState(m_iAttackState);
    }
    if (IsAttackPressed(this) == TTRUE && Unk129(m_iUnk0C) == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        m_uiPlayerFlags |= FLAG_NextAttack;
    }
    if (IsAttackPressed(this) == TTRUE && CanAttack() == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        FindTarget(GetTargetRange(), GetTargetMinDot(), GetTargetAngle());
        m_iAttackState = GetFirstAttackState();
        m_uiNumAttacks = 1;
        m_uiPlayerFlags &= ~FLAG_NextAttack;
        m_uiPlayerFlags |= FLAG_Attacking;
        SetState(m_iAttackState);
    }
    if (IsSpecialPressed(this) == TTRUE && CanUseSpecial() == TTRUE) {
        m_uiButtons |= BUTTON_Special;
        TFLOAT fRange = TUnk7F086C1C::ms_pSingleton->m_iLevel == 9 ? ms_pData->m_fUnk138 : GetSpecialRange();
        FindTarget(fRange, GetSpecialMinDot(), GetSpecialAngle());
        SetState(GetSpecialState());
        if (m_iUnk120 == TTRUE)
            m_pEntry->UseEnergy(GetSpecialCost());
    }
    if (Unk129(m_iUnk0C) == TTRUE && GetMotor()->IsLaunched() == TTRUE) {
        // Don't lunge off an edge.
        TVector4 vPosition = GetPosition();
        AGroundFunctor oFunctor;
        TFLOAT fDistance = 1.0f;
        vPosition.y -= 0.1f;
        if (!TUnk7F07DB04::GetSingleton()->Unk7F07D228(vPosition, TVector4::VEC_POSY, fDistance, GetCollisionObject(), &oFunctor, 0, m_iUnk60,
                                                       0x27))
            GetMotor()->SetVelocity(TVector4::VEC_ZERO);
    }
}

TBOOL APlayerEntity::CanGoOnAttacking()
{
    if (IsTrapped() != TTRUE && (HasPlayerFlag(FLAG_HasHit) || HasPlayerFlag(FLAG_Attacking) || s_cvUnlimitedChaining.GetBool()) &&
        GetMotor()->IsOnGround(0.3f))
        return Unk147(m_iUnk0C);
    return TFALSE;
}

void APlayerEntity::Unk120(TFLOAT a_fDeltaTime)
{
    if (m_pEntry->m_fUnk1C == ms_pData->m_fUnk38 && IsUsePressed(this) == TTRUE) {
        m_uiButtons |= BUTTON_Use;
        m_pEntry->UseEnergy(m_pEntry->m_fUnk1C);
    }
}

void APlayerEntity::UpdateUse(TFLOAT a_fDeltaTime)
{
    if (IsUsePressed(this) == TTRUE && CanUse() == TTRUE) {
        m_uiButtons |= BUTTON_Use;
        FindUsable();
        if (m_pUsable)
            m_pUsable->HandleEntityIO(this, AEntityIOPacket(2, TNULL));
    }
}

TVector4 APlayerEntity::GetDesiredFacing()
{
    if (IsClimbState(m_iUnk0C) == TTRUE)
        return m_vClimbNormal * -1.0f;
    if (IsCatapultState(m_iUnk0C) == TTRUE)
        return (const TVector4 &)GetTransform().m_f31;
    if (IsAttackState(m_iUnk0C) == TTRUE && m_pTarget) {
        TVector4 vDirection = m_pTarget->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        return vDirection;
    }
    if (IsFloatState(m_iUnk0C) == TTRUE) {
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
        TUnk80135098::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
        TFLOAT fStick = vStick.Magnitude();
        if (m_pShell)
            return pStates->m_iShellRun;
        if (HasZoneFlag(ZONEFLAG_Walk) == TTRUE || fStick < ms_pData->m_fUnk54) {
            if (HasPlayerFlag(FLAG_Wading))
                return pStates->m_iWade;
            return pStates->m_iWalk;
        }
        return pStates->m_iRun;
    }
    if (m_pShell)
        return pStates->m_iShellIdle;
    if (HasPlayerFlag(FLAG_Wading))
        return pStates->m_iWadeIdle;
    if (HasPlayerFlag(FLAG_AltIdle))
        return pStates->m_iAltIdle;
    return pStates->m_iIdle;
}

TINT APlayerEntity::GetClimbState()
{
    const ClimbStates *pStates = GetClimbStates();
    TUnk7F0BE9A4 *pMotor = GetMotor();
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
        return pStates->m_iDown;
    return pStates->m_iUp;
}

TBOOL APlayerEntity::CanBounce()
{
    if (IsTrapped())
        return TFALSE;
    if (IsMoveState(m_iUnk0C) == TTRUE)
        return TTRUE;
    GetStates();
    if (IsJumpState(m_iUnk0C))
        return TTRUE;
    return Unk141(m_iUnk0C) == TTRUE;
}

TBOOL APlayerEntity::CanJump()
{
    if (IsTrapped() || HasZoneFlag(ZONEFLAG_NoJump))
        return TFALSE;
    if (IsClimbState(m_iUnk0C) == TTRUE && m_iUnk0C != GetClimbStates()->m_iClimbDown && m_iUnk0C != GetClimbStates()->m_iClimbOff &&
        m_iUnk0C != GetClimbStates()->m_iLeap && m_iUnk0C != GetClimbStates()->m_iLeapFall)
        return TTRUE;
    if (m_bInDeathZone == TTRUE)
        return TFALSE;
    const States *pStates = GetStates();
    if (m_iUnk0C == pStates->m_iBounce || m_iUnk0C == pStates->m_iBounceFall || m_iUnk0C == pStates->m_iRunBounce ||
        m_iUnk0C == pStates->m_iRunBounceFall)
        return TTRUE;
    if (GetMotor()->m_iState == 2 && ((((ABaseEntity *)GetMotor()->m_pGroundObject)->GetFlags() & 0x8) ||
                                      (((ABaseEntity *)GetMotor()->m_pGroundObject)->GetFlags() & 0x10) ||
                                      ((ABaseEntity *)GetMotor()->m_pGroundObject)->IsFlagged(0x20)))
        return TFALSE;
    if (IsMoveState(m_iUnk0C) == TTRUE || m_iUnk0C == pStates->m_iJumpLand || m_iUnk0C == pStates->m_iRunJumpLand ||
        m_iUnk0C == pStates->m_iDoubleJumpLand || m_iUnk0C == pStates->m_iRunDoubleJumpLand || m_iUnk0C == pStates->m_iFall ||
        m_iUnk0C == pStates->m_iFallLand)
        return TTRUE;
    return Unk141(m_iUnk0C) == TTRUE;
}

TBOOL APlayerEntity::CanMove()
{
    if (IsClimbState(m_iUnk0C) != TTRUE && IsRecoilState(m_iUnk0C) != TTRUE && IsDeadState(m_iUnk0C) != TTRUE && Unk129(m_iUnk0C) != TTRUE && IsTrapped() != TTRUE && IsCatapultState(m_iUnk0C) != TTRUE && GetStates()->m_iShellPickUp != m_iUnk0C && GetStates()->m_iShellReady != m_iUnk0C && IsPoundState(m_iUnk0C) != TTRUE && GetStates()->m_iWadeJump != m_iUnk0C) {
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
    TINT iState = m_iUnk0C;
    if (!GetMotor()->IsOnGround(0.3f) &&
        (iState == pStates->m_iJump || iState == pStates->m_iJumpFall || iState == pStates->m_iRunJump || iState == pStates->m_iRunJumpFall ||
         iState == pStates->m_iBounce || iState == pStates->m_iRunBounce) &&
        !HasZoneFlag(ZONEFLAG_NoJump))
        return TTRUE;
    if (!GetMotor()->IsOnGround(g_fOnGroundTime) && IsRecoilState(m_iUnk0C) && HasPlayerFlag(FLAG_CanDoubleJump) &&
        (!m_iUnk120 || m_pEntry->m_iUnk18 > 0))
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
    if (IsTrapped() || !GetMotor()->IsOnGround(0.3f))
        return TFALSE;
    if (IsMoveState(m_iUnk0C) == TTRUE)
        return TTRUE;
    return Unk145(m_iUnk0C) == TTRUE;
}

TBOOL APlayerEntity::CanUseSpecial()
{
    if (IsTrapped() || m_bInDeathZone || (m_iUnk120 && GetSpecialCost() * m_pEntry->GetEnergyFactor() > m_pEntry->m_fUnk1C))
        return TFALSE;
    if (IsMoveState(m_iUnk0C) == TTRUE || IsJumpState(m_iUnk0C) == TTRUE || GetStates()->m_iFall == m_iUnk0C)
        return TTRUE;
    return Unk145(m_iUnk0C) == TTRUE;
}

TBOOL APlayerEntity::CanUse()
{
    if (!GetMotor()->IsOnGround(0.3f) && !IsCatapultState(m_iUnk0C))
        return TFALSE;
    TINT iState = m_iUnk0C;
    if (IsMoveState(iState) == TTRUE)
        return TTRUE;
    if (Unk149(iState) == TTRUE)
        return TTRUE;
    return GetStates()->m_iCatapult == iState;
}

void APlayerEntity::FindTarget(TFLOAT a_fRange, TFLOAT a_fMinDot, TFLOAT a_fAngle)
{
    m_pTarget = TNULL;
    // Along the ground it stands on.
    const TVector4 &rcNormal = GetMotor()->IsOnGround(0.3f) ? GetMotor()->m_vGroundNormal : TVector4::VEC_NEGY;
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
    TVector4 vFrom = GetPosition() - vForward * m_fUnk68;

    TUINT32 uiCount;
    ATargetFilter oFilter;
    TUnk7F0C4B38Result *pResults = TUnk80135530::ms_pSingleton->Unk7F0C6D70(vFrom, a_fRange, &uiCount, &oFilter, TTRUE, 500, 0, TTRUE);
    if (!uiCount)
        return;
    TFLOAT fBest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (pEntity->m_iUnk0E == m_iUnk0E)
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
        TFLOAT fHeight = TMath::Abs(TVector4::Unk7F299680(vAlong, vAxis, a_fAngle).y);
        TFLOAT fLowest = GetBasePosition().y + fHeight;
        TFLOAT fHighest = GetBasePosition().y - fHeight;
        if (fTop > fLowest || fBottom < fHighest)
            continue;
        fDot = (fDot - a_fMinDot) / (1.0f - a_fMinDot);
        fDot = TMath::Max(fDot, 0.00001f);
        TFLOAT fScore = fDistance / fDot;
        switch (pEntity->Unk7F0C29B4()) {
        case 0:
            fScore *= 2.0f;
            break;
        case 1:
            break;
        case 2:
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
        TVector4 vNormal = GetMotor()->IsOnGround(0.3f) ? GetMotor()->m_vGroundNormal : TVector4::VEC_NEGY;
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
    if (a_pEntity->IsFlagged(0x20) || a_pEntity->IsFlagged(0x40) || (a_pEntity->GetFlags() & 0x10))
        bResult = TTRUE;
    return bResult;
}

void APlayerEntity::FindUsable()
{
    m_pUsable = TNULL;
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults =
        TUnk80135530::ms_pSingleton->Unk7F0C6D70(GetPosition(), ms_pData->m_fUnk74, &uiCount, &AUsableFilter(), TTRUE, 500, 0, TTRUE);
    if (!uiCount)
        return;
    TFLOAT fBest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        TVector4 vTo = pEntity->GetPosition() - GetPosition();
        TFLOAT fDistance = vTo.NormaliseMag();
        if (pEntity->IsFlagged(0x200000)) {
            if (!fn_7F18F8C0(GetBasePosition(), GetHalfSize(), pEntity->GetBasePosition(), pEntity->GetTransform(), pEntity->GetHalfSize()))
                continue;
            fDistance = 0.0f;
        } else if (fDistance > pEntity->Unk7F0C29A0()) {
            continue;
        }
        TFLOAT fDot = (TVector4::DotProduct3((const TVector4 &)GetTransform().m_f31, vTo) + 1.0f) * 0.5f;
        fDot = TMath::Max(fDot, 0.0001f);
        fDistance /= fDot;
        switch (pEntity->Unk7F0C2998()) {
        case 0:
            fDistance *= 2.0f;
            break;
        case 1:
            break;
        case 2:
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
    if (!m_iUnk120)
        return;
    if ((m_uiButtons & BUTTON_Jump) && !TUnk80135098::ms_pSingleton->IsActionDown(ACTION_Jump, m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Jump;
    if ((m_uiButtons & BUTTON_Attack) && !TUnk80135098::ms_pSingleton->IsActionDown(GetAttackAction(), m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Attack;
    if ((m_uiButtons & BUTTON_Special) && !TUnk80135098::ms_pSingleton->IsActionDown(GetSpecialAction(), m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Special;
    if ((m_uiButtons & BUTTON_Use) && !TUnk80135098::ms_pSingleton->IsActionDown(ACTION_Use, m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Use;
    if ((m_uiButtons & BUTTON_Swap) && !TUnk80135098::ms_pSingleton->IsActionDown(ACTION_Swap, m_pEntry->GetController()))
        m_uiButtons ^= BUTTON_Swap;
}

void APlayerEntity::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection)
{
    if (!IsClimbState(m_iUnk0C)) {
        ACharEntity::ApplyRecoil(a_iRecoil, a_rcDirection);
        return;
    }
    // Off the wall.
    GetMotor()->SetFacing(m_vClimbNormal * -1.0f);
    TFLOAT fForce = ms_pEntityData->m_aRecoils[2].m_fForce;
    TFLOAT fDrag = ms_pEntityData->m_aRecoils[2].m_fUnk0C;
    TFLOAT fLift = ms_pEntityData->m_aRecoils[2].m_fLift;
    TFLOAT fTime = ms_pEntityData->m_aRecoils[2].m_fUnk08;
    TVector4 vVelocity = m_vClimbNormal;
    vVelocity.Multiply(fForce * GetRecoilFactor() + ms_pData->m_fUnk2C);
    vVelocity.y = -fLift * GetRecoilFactor();
    GetMotor()->Launch(vVelocity, fTime, fDrag, TFALSE);
    OnRecoil(4);
}

void APlayerEntity::OnRecoil(TINT a_iRecoil)
{
    const States *pStates = GetStates();
    switch (a_iRecoil) {
    case 0:
        break;
    case 1:
        Vibrate(1);
        SetState(pStates->m_iRecoil1);
        break;
    case 2:
        Vibrate(4);
        SetState(pStates->m_iRecoil2);
        break;
    case 3:
        Vibrate(7);
        SetState(pStates->m_iRecoil3);
        break;
    case 4:
        Vibrate(5);
        SetState(pStates->m_iKnockUp);
        break;
    case 5:
        Vibrate(8);
        SetState(pStates->m_iBlownUp);
        break;
    }
}

TBOOL APlayerEntity::UpdateKnock(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    TINT iState = m_iUnk0C;
    if (iState == pStates->m_iKnockLand || iState == pStates->m_iBlownLand) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(m_iUnk0C)) {
            if (m_iUnk120 == TTRUE && m_pEntry->m_iUnk18 <= 0)
                SetState(pStates->m_iDead);
            else if (iState == pStates->m_iKnockLand)
                SetState(pStates->m_iKnockGetUp);
            else
                SetState(pStates->m_iBlownGetUp);
        }
    } else if (iState == pStates->m_iKnockGetUp || iState == pStates->m_iBlownGetUp) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(m_iUnk0C)) {
            SetState(GetMoveState());
            return TTRUE;
        }
    } else if (iState == pStates->m_iRecoil1 || iState == pStates->m_iRecoil2 || iState == pStates->m_iRecoil3) {
        if (Unk7F0C21CC() == TTRUE) {
            if (m_iUnk120 == TTRUE && m_pEntry->m_iUnk18 <= 0) {
                SetState(pStates->m_iDie);
            } else {
                SetState(GetMoveState());
                return TTRUE;
            }
        }
    } else if (iState == pStates->m_iKnockUp) {
        if (GetMotor()->IsOnGround(0.04f) == TTRUE && GetMotor()->GetVelocity().y >= -0.001f)
            SetState(pStates->m_iKnockLand);
    } else if (iState == pStates->m_iBlownUp) {
        if (GetMotor()->IsOnGround(0.04f) == TTRUE && GetMotor()->GetVelocity().y >= -0.001f)
            SetState(pStates->m_iBlownLand);
    } else {
        return TTRUE;
    }
    return TFALSE;
}

void APlayerEntity::UpdateDeath(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (pStates->m_iDie == m_iUnk0C) {
        if (Unk7F0C21CC() == TTRUE)
            SetState(pStates->m_iDead);
    } else if (pStates->m_iDead == m_iUnk0C) {
        if (TUnk8013558C::ms_pSingleton->m_bUnk3C == TTRUE) {
            SetState(pStates->m_iAllDead);
        } else if (Unk7F0C21CC() == TTRUE) {
            m_pEntry->Refill();
            SetState(pStates->m_iRevive);
        }
    } else if (pStates->m_iRevive == m_iUnk0C) {
        if (Unk7F0C21CC() == TTRUE)
            SetState(GetMoveState());
    } else if (pStates->m_iRestart == m_iUnk0C) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(pStates->m_iRestart))
            SetState(GetMoveState());
    }
}

void APlayerEntity::GetStickDirection(TVector4 &a_rvDirection)
{
    if (!m_iUnk120)
        return;
    TVector2 vStick;
    TUnk80135098::ms_pSingleton->GetStick(&vStick, m_pEntry->GetController());
    TVector3 vForward = TUnk80135134::ms_pSingleton->Unk7F029DBC()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD).AsVector3();
    TVector3 vRight = TUnk80135134::ms_pSingleton->Unk7F029DBC()->GetMatrix().AsBasisVector4(BASISVECTOR_RIGHT).AsVector3();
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
    if (IsClimbState(m_iUnk0C) == TTRUE && m_iUnk0C != GetClimbStates()->m_iClimbDown && m_iUnk0C != GetClimbStates()->m_iClimbOff) {
        // Not away from the wall.
        TVector4 vMove = a_rcPosition - GetPosition();
        vMove.Normalise();
        if (TMath::Abs(vMove.Unk7F299154(m_vClimbNormal)) > 0.01f)
            return;
    }
    ACharEntity::SetPosition(a_rcPosition);
}

TBOOL APlayerEntity::CanSwap()
{
    if (GetBehaviour()->IsEnabled())
        return TFALSE;
    if (TUnk8013558C::ms_pSingleton->Unk7F10EC08())
        return TFALSE;
    if (IsMoveState(m_iUnk0C))
        return TTRUE;
    if (Unk151(m_iUnk0C))
        return TTRUE;
    return TFALSE;
}

void APlayerEntity::UpdateSwap(TFLOAT a_fDeltaTime)
{
    if (IsSwapPressed(this) == TTRUE && CanSwap() == TTRUE) {
        m_uiButtons |= BUTTON_Swap;
        APlayerEntity *pOther = FindOtherCharacter();
        if (pOther)
            TUnk8013558C::ms_pSingleton->ChangeCharacter(this, pOther);
    }
}

APlayerEntity *APlayerEntity::FindOtherCharacter()
{
    TFLOAT fRange = ms_pData->m_fUnk08;
    TFLOAT fDistanceWeight = ms_pData->m_fUnk0C;
    APlayerFilter oFilter(this);
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = TUnk80135530::ms_pSingleton->Unk7F0C6D70(GetPosition(), fRange, &uiCount, &oFilter, TTRUE, 500, 0, TTRUE);
    if (!uiCount)
        return TNULL;
    APlayerEntity *pBest = TNULL;
    TFLOAT fBest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
        if (pPlayer->m_iUnk120 == TTRUE || ((APlayerBehaviour *)pPlayer->GetBehaviour())->m_eForced == 3)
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
    case 18:
        InitCowerState();
        break;
    case 20:
        InitUseState();
        break;
    case 24:
        InitHintState();
        break;
    case 26:
        InitCelebrateState();
        break;
    case 25:
        InitIdleState();
        break;
    case 19:
    case 23:
        InitMoveState();
        break;
    case 21:
    case 27:
        SetState(GetStates()->m_iRun);
        break;
    case 22:
        SetState(GetStates()->m_iWalk);
        break;
    }
    ACharEntity::StartStatesForTask(a_eTask);
}

TBOOL APlayerEntity::UpdateTrapped(TFLOAT a_fDeltaTime)
{
    if (!IsTrapped())
        return TFALSE;
    if (m_iUnk120)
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

TBOOL APlayerEntity::Unk7F1088E4()
{
    if (!m_iUnk120)
        return IsFloatState(m_iUnk0C) != TFALSE;
    return TTRUE;
}

TBOOL APlayerEntity::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case 18:
        return UpdateCowerState();
    case 20:
        return UpdateUseState();
    case 26:
        return UpdateCelebrateState();
    case 25:
        return UpdateIdleState(a_fDeltaTime);
    case 19:
    case 21:
    case 22:
    case 23:
    case 27:
        return UpdateMoveState(a_fDeltaTime);
    case 24:
        return UpdateHintState(a_fDeltaTime);
    default:
        return ACharEntity::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void APlayerEntity::HandleTaskFailed(TINT a_eTask)
{
    if (IsClimbState(m_iUnk0C))
        SetState(GetClimbStates()->m_iIdle);
    else
        ACharEntity::HandleTaskFailed(a_eTask);
}

void APlayerEntity::HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone)
{
    const States *pStates = GetStates();
    TINT iState = m_iUnk0C;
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
    SetState(HasPlayerFlag(FLAG_Wading) ? GetStates()->m_iWadeIdle : GetStates()->m_iIdle);
}

void APlayerEntity::InitMoveState()
{
    const States *pStates = GetStates();
    if (GetPathfinding()->GetNavigator()->GetMoveType() == 1) {
        GetMotor()->m_fSpeed = ms_pData->m_fUnk10;
        if (CanDoubleJump())
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunDoubleJump : pStates->m_iDoubleJump);
        else
            SetState(GetMotor()->m_fCurrentSpeed > g_fMinSpeed ? pStates->m_iRunJump : pStates->m_iJump);
    } else if (GetPathfinding()->GetNavigator()->GetMoveType() == 3 || IsClimbState(m_iUnk0C)) {
        SetState(GetClimbStates()->m_iIdle);
    } else {
        GetMotor()->m_fSpeed = HasZoneFlag(ZONEFLAG_Walk) ? ms_pData->m_fUnk18 : ms_pData->m_fUnk10;
        SetState(HasPlayerFlag(FLAG_Wading) ? pStates->m_iWade : pStates->m_iRun);
    }
}

TBOOL APlayerEntity::UpdateMoveState(TFLOAT a_fDeltaTime)
{
    if (GetPathfinding()->GetNavigator()->GetMoveType() != 1 || GetPathfinding()->GetNavigator()->GetMoveType() != 3) {
        if (HasZoneFlag(ZONEFLAG_Walk))
            GetMotor()->m_fSpeed = ms_pData->m_fUnk18;
        else if (GetMotor()->m_fSpeed < ms_pData->m_fUnk10)
            GetMotor()->m_fSpeed = ms_pData->m_fUnk10;
        SetState(HasPlayerFlag(FLAG_Wading) ? GetStates()->m_iWade : GetStates()->m_iRun);
    }
    return TFALSE;
}

void APlayerEntity::InitAttackState()
{
    if (GetBehaviour()->GetSelectedEnemy()) {
        m_uiPlayerFlags |= FLAG_Attacking;
        m_iAttackState = GetFirstAttackState();
        m_pTarget = GetBehaviour()->GetSelectedEnemy();
        m_uiNumAttacks = 1;
        SetState(m_iAttackState);
    }
}

TBOOL APlayerEntity::UpdateAttackState(TFLOAT a_fDeltaTime) { return !Unk129(m_iUnk0C); }

void APlayerEntity::InitCelebrateState() { SetState(GetStates()->m_iCelebrate); }

TBOOL APlayerEntity::UpdateCelebrateState() { return Unk7F0C471C(); }

TBOOL APlayerEntity::IsStruggling()
{
    if (!m_iUnk120)
        return ARandom::ms_pSingleton->m_oRandom.GetFloat() <= 0.01f;
    TVector2 vLastStick = m_vLastStick;
    TUnk80135098::ms_pSingleton->GetStick(&m_vLastStick, m_pEntry->GetController());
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
    if (IsFidgetState(m_iUnk0C) == TTRUE) {
        if (m_fUnk6C > m_fStateLength)
            SetState(iIdle);
    } else if (m_iUnk0C == iIdle && m_fUnk6C > m_fFidgetTime) {
        TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
        m_fFidgetTime = rRandom.GetFloatMinMax(ms_pData->m_fUnkBC, ms_pData->m_fUnkC0);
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
    return IsJumpState(m_iUnk0C) == TTRUE && !GetMotor()->IsOnGround(g_fOnGroundTime) &&
           TMath::Abs(GetMotor()->GetVelocity().y) < ms_pData->m_fUnkC4;
}

void APlayerEntity::UpdatePound(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (IsAttackPressed(this) == TTRUE && CanPound() == TTRUE) {
        m_uiButtons |= BUTTON_Attack;
        SetState(pStates->m_iPound);
    }
    if (pStates->m_iPound == m_iUnk0C && Unk7F0C21CC() == TTRUE)
        SetState(pStates->m_iPoundFall);

    if (pStates->m_iPoundFall == m_iUnk0C) {
        if (GetMotor()->IsOnGround(0.04f) == TTRUE) {
            if (GetMotor()->m_iState == 2 && CanHit((ABaseEntity *)GetMotor()->m_pGroundObject)) {
                TVector4 vDirection = ((ABaseEntity *)GetMotor()->m_pGroundObject)->GetPosition() - GetPosition();
                vDirection.NormaliseXZ();
                AAttackMessage oMessage(14, GetPosition(), ms_pData->m_iUnkD8, ms_pData->m_iUnkDC, vDirection, 0);
                AEntityIOPacket oPacket(5, &oMessage);
                ((ABaseEntity *)GetMotor()->m_pGroundObject)->HandleEntityIO(this, oPacket);
                if (((ABaseEntity *)GetMotor()->m_pGroundObject)->IsFlagged(0x20) ||
                    (((ABaseEntity *)GetMotor()->m_pGroundObject)->GetFlags() & 0x10)) {
                    // It bounces off.
                    vDirection.Negate3(vDirection);
                    TVector4 vVelocity = vDirection;
                    vVelocity *= ms_pData->m_fUnk10;
                    vVelocity.y = ms_pData->m_fUnkD0;
                    GetMotor()->SetVelocity(vVelocity);
                    return;
                }
            }
            SetState(pStates->m_iPoundLand);
        }
    } else if (pStates->m_iPoundLand == m_iUnk0C) {
        if (Unk7F0C21CC() == TTRUE)
            SetState(GetMoveState());
    }
}

void APlayerEntity::InitUseState()
{
    TINT iState = GetStates()->m_iUse;
    SetState(iState);
    m_fStateLength = GetPoseController()->GetPoseLength(iState);
    m_pUsable->HandleEntityIO(this, AEntityIOPacket::ms_oPacket1);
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
        TModelAnimInterface *pAnimations = GetModelComponent()->m_pModelInstance->m_pUnk48;
        if (!(m_uiPlayerFlags & FLAG_HintAnimation)) {
            if (m_fHintTime <= 0.0f) {
                m_iHintAnimation = pAnimations->Unk7F028700(pHint->GetAnimation());
                pAnimations->Unk7F02885C(0.15f);
                if (m_iHintAnimation >= 0) {
                    pAnimations->Unk7F028614(m_iHintAnimation, 0.15f, 1.0f, 1.0f);
                    m_uiPlayerFlags |= FLAG_HintAnimation;
                } else {
                    pAnimations->Unk7F028814();
                    m_fHintTime = 100.0f;
                }
            }
        } else if (!pAnimations->Unk7F0286CC(m_iHintAnimation) || pAnimations->Unk7F028888(m_iHintAnimation)) {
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
    if (GetStates()->m_iUse == m_iUnk0C) {
        if (m_fUnk6C < m_fStateLength)
            return TFALSE;
        SetState(GetStates()->m_iIdle);
    }
    return TTRUE;
}

void APlayerEntity::Restart()
{
    Unk7F08C204();
    m_pEntry->Refill();
    SetState(GetStates()->m_iRestart);
}

void APlayerEntity::SetVisible(TBOOL a_bVisible)
{
    ACharEntity::SetVisible(a_bVisible);
    m_oShadow.SetFlag2(a_bVisible);
}

TBOOL APlayerEntity::HasBlownUpEnemy(TFLOAT a_fAngle, TFLOAT a_fMinDot, TFLOAT a_fRange, TFLOAT a_fHeight)
{
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = TUnk80135530::ms_pSingleton->Unk7F0C6D70(GetPosition(), a_fRange, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    TVector4 vForward = (const TVector4 &)GetTransform().m_f31;
    vForward.RotateY(a_fAngle);
    TFLOAT fBottom = GetPosition().y;
    TFLOAT fTop = fBottom - a_fHeight;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (this == pEntity || !pEntity->IsFlagged(0x20) || !pEntity->GetCollisionObject())
            continue;
        if (!pEntity->GetCollisionObject()->IsInGroup(GetCollisionObject()->m_iUnk8C))
            continue;
        TVector4 vTo = pEntity->GetPosition() - GetPosition();
        if (vTo.MagnitudeXZ() - pEntity->m_fUnk68 > a_fRange)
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
        if (m_iUnk120 == TTRUE && m_pEntry->m_iUnk18 <= 0)
            SetState(GetStates()->m_iDead);
        else
            SetState(GetMoveState());
        GetPoseController()->m_bNoBlend = TTRUE;
        GetPoseController()->Tick(0.0166f);
        if (!IsFlagged(0x800))
            OnLODChanging(0x800);
        m_pFlags->m_uFlags &= ~0xE00;
        m_pFlags->m_uFlags |= 0x1800;
        m_iUnk60 = m_iUnk120 ? 0x100 : 1;
    } else {
        TVector4 vVelocity = GetMotor()->GetVelocity();
        vVelocity.y = vVelocity.y < 0.0f ? 0.0f : vVelocity.y;
        GetMotor()->SetVelocity(vVelocity);
        m_iUnk60 = 0;
        if (m_pShell) {
            m_pShell->HandleEntityIO(this, AEntityIOPacket::ms_oPacket14);
            m_pShell = TNULL;
        }
        SetState(GetStates()->m_iIdle);
    }
}

void APlayerEntity::UpdateFloating(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    if (!GetMotor()->IsOnGround(0.3f) && (HasPlayerFlag(FLAG_InWind) || HasPlayerFlag(FLAG_InBobbingWind)) == TTRUE && !IsRecoilState(m_iUnk0C) &&
        !IsDeadState(m_iUnk0C)) {
        TVector2 vTilt;
        vTilt.x = GetMotor()->GetVelocity().x / ms_pData->m_fUnk10 * ms_pData->m_fUnk68;
        vTilt.y = GetMotor()->GetVelocity().z / ms_pData->m_fUnk10 * ms_pData->m_fUnk68;
        TVector2 vChange = vTilt - m_vTilt;
        if (vChange.NormalizeMag() > ms_pData->m_fUnk6C * a_fDeltaTime)
            m_vTilt += vChange * ms_pData->m_fUnk6C * a_fDeltaTime;
        else
            m_vTilt = vTilt;
        if (HasPlayerFlag(FLAG_InBobbingWind))
            m_fBobTime += a_fDeltaTime;
        if (!IsFloatState(m_iUnk0C) && GetMotor()->GetVelocity().y > g_fEpsilon)
            SetState(pStates->m_iFloat);
    } else if (m_iUnk0C == pStates->m_iFloat) {
        SetState(pStates->m_iRunJumpFall);
    }
}

void APlayerEntity::UpdateShell(TFLOAT a_fDeltaTime)
{
    const States *pStates = GetStates();
    TINT iState = m_iUnk0C;
    if (IsSpecialPressed(this) == TTRUE && (pStates->m_iShellRun == iState || pStates->m_iShellIdle == iState)) {
        m_uiButtons |= BUTTON_Special;
        TFLOAT fRange = TUnk7F086C1C::ms_pSingleton->m_iLevel == 9 ? ms_pData->m_fUnk138 : GetSpecialRange();
        FindTarget(fRange, GetSpecialMinDot(), GetSpecialAngle());
        SetState(pStates->m_iShellThrow);
    }
    if (iState == pStates->m_iShellPickUp) {
        if (Unk7F0C21CC() == TTRUE)
            SetState(pStates->m_iShellReady);
    } else if (iState == pStates->m_iShellReady) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(iState))
            SetState(pStates->m_iShellIdle);
    } else if (iState == pStates->m_iShellThrow) {
        if (Unk7F0C21CC() == TTRUE) {
            APickupableComponent::ThrowData oData(TTRUE, GetAimDirection());
            AEntityIOPacket oPacket(24, &oData);
            m_pShell->HandleEntityIO(this, oPacket);
            m_pShell = TNULL;
            SetState(pStates->m_iShellDrop);
        }
    } else if (iState == pStates->m_iShellDrop) {
        if (GetTimeInState() > GetPoseController()->GetPoseLength(iState))
            SetState(GetMoveState());
    }

    TINT iNewState = m_iUnk0C;
    if (IsShellState(GetStates(), iNewState) == TTRUE) {
        // In its hand.
        TMatrix44 oHand;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oHand);
        TMatrix44 oShell;
        m_pShell->GetModelComponent()->m_pModelInstance->Unk7F0269EC(m_iShellNode, &oShell);
        oShell.Invert(oShell);
        TMatrix44 oMatrix = oHand * oShell * s_oRotateY180;
        m_pShell->SetPosition(oMatrix.GetTranslation());
        m_pShell->SetMatrix(oMatrix);
    }
}

void APlayerEntity::UpdateLost(TFLOAT a_fDeltaTime)
{
    if ((GetFlags() & 0xE00) == 0x800) {
        m_fLostTime = 0.0f;
        return;
    }
    TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
    if (!pPlayers->m_oUnk04.Size())
        return;
    APlayerEntity *pMain = pPlayers->Unk7F10E2B8(pPlayers->m_iUnk50)->m_pPlayer;
    if (m_iUnk120) {
        if (this == pMain)
            return;
        if (m_fLostTime < ms_pData->m_fUnkF8 && m_fLostTime + a_fDeltaTime >= ms_pData->m_fUnkF8)
            fn_7F0159FC(Unk93(), GetPosition(), -1, -1.0f);
        m_fLostTime += a_fDeltaTime;
        if (m_fLostTime > ms_pData->m_fUnkF4 && TeleportTo(pMain, TFALSE)) {
            if (m_pEntry->m_iUnk18 <= 0)
                m_pEntry->Refill();
            TUnk8013558C::ms_pSingleton->Unk7F10EBF4();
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
        if (m_fLostTime > ms_pData->m_fUnk100) {
            m_fTeleportDelay = ms_pData->m_fUnk104;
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
        TFLOAT fStep = g_fTwoPi / (TFLOAT)ms_pData->m_iUnkFC;
        for (TINT i = 0; i < ms_pData->m_iUnkFC; i++) {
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
    if (TUnk7F07DB04::GetSingleton()->Unk7F07C0D8(vCenter, GetHalfSize(), TNULL, TNULL, 2, m_iUnk60, 0x27))
        return TFALSE;
    TBOOL bOnWorld = TTRUE;
    if (a_bFindGround) {
        TFLOAT fDistance = fHalfHeight * 2.0f;
        TUnk7F082750 *pGround = TUnk7F07DB04::GetSingleton()->Unk7F07D228(vCenter, TVector4::VEC_POSY, fDistance, GetCollisionObject(), TNULL, 0,
                                                                         a_bOnGround ? 1 : 0x100, 4);
        if (!fn_7F0C1964(pGround, TVector4::VEC_ZERO))
            return TFALSE;
        vCenter.y += fDistance;
        bOnWorld = pGround->m_iType == 0;
    }
    SetState(GetStates()->m_iIdle);
    if (m_iUnk120) {
        TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
        pPlayers->Unk7F10E2B8(pPlayers->Unk7F10EB48(this))->HideIcon();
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
        GetSchedule()->Unk7F16150C();
        GetSchedule()->StartSchedule(BASESCHEDULE_Idle);
    } else if (IsClimbState(m_iUnk0C) == TTRUE) {
        SetState(GetStates()->m_iIdle);
    }
}

const TVector4 &APlayerEntity::GetFacing()
{
    TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
    TUnk7F10E30CEntry *pPlayer = pPlayers->Unk7F10E2B8(pPlayers->Unk7F10EB48(this));
    if (pPlayer && TVector4::VEC_ZERO.IsEqual(pPlayer->m_oUnkC0.m_vDirection) != TTRUE)
        return pPlayer->m_oUnkC0.m_vDirection;
    return GetMotor()->m_vFacing;
}

void APlayerEntity::StopMoving() { SetState(GetStates()->m_iIdle); }

TINT APlayerEntity::GetNumSpecials()
{
    TFLOAT fCost = GetSpecialCost();
    TFLOAT fNumber = 0.0f;
    if (fCost > 0.0f)
        fNumber = m_pEntry->m_fUnk1C / fCost;
    return TMath::FloorToInt(fNumber);
}

TINT APlayerEntity::Unk93() { return 0x34; }

void APlayerEntity::Vibrate(TINT a_iKind)
{
    if (m_pEntry) {
        if (m_pEntry->GetController().IsValid() == TTRUE)
            TUnk7F00C870::ms_pSingleton->Play(m_pEntry->GetController().GetIndex(), a_iKind, TUnk8013558C::ms_pSingleton->Unk7F10EB48(this), 0, 0);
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
    TUnk7F10E30CEntry *pEntry = m_pEntry;
    if (pEntry) {
        pMessage->m_iDamage = (TUINT)((TFLOAT)(TUINT)pMessage->m_iDamage * pEntry->GetDamageFactor());
        pMessage->m_iUnk40 = pEntry->HasDamageBoost();
    } else {
        pMessage->m_iDamage = 0;
    }
}

TINT APlayerEntity::GetAttackAction()
{
    TINT iAction = ACTION_Attack;
    if (m_pEntry)
        iAction = m_pEntry->m_iUnk124;
    return iAction;
}

TINT APlayerEntity::GetSpecialAction()
{
    TINT iAction = ACTION_Special;
    if (m_pEntry)
        iAction = m_pEntry->m_iUnk120;
    return iAction;
}

TVector4 APlayerEntity::GetRecoilVelocity() { return m_vRecoilDirection * 1.7f; }

TFLOAT APlayerEntity::GetRecoilTime()
{
    switch (m_iRecoil) {
    case 1:
        return ms_pData->m_fUnk124;
    case 2:
        return ms_pData->m_fUnk128;
    case 4:
        return ms_pData->m_fUnk130;
    case 3:
        return ms_pData->m_fUnk12C;
    case 5:
        return ms_pData->m_fUnk134;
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

inline TINT APlayerEntity::GetCharacter() { return -1; }
inline TBOOL APlayerEntity::IsTrapped() { return m_bTrapped; }
inline TINT APlayerEntity::Unk85() { return 0; }
inline TINT APlayerEntity::Unk86() { return 0; }
inline TINT APlayerEntity::Unk102() { return -1; }
inline TINT APlayerEntity::Unk103() { return 0; }
inline TINT APlayerEntity::GetNextAttackState(TINT a_iState) { return -1; }
inline TBOOL APlayerEntity::Unk128(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk129(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk141(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk145(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk147(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk149(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk151(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::Unk153(TINT a_iState) { return TFALSE; }
inline void APlayerEntity::InitCowerState() {}
inline TBOOL APlayerEntity::UpdateCowerState() { return TTRUE; }
inline TFLOAT APlayerEntity::GetStepUpHeight() { return ms_pData->m_fUnk58; }

inline TBOOL APlayerEntity::IsAttackState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (Unk129(a_iState) || Unk128(a_iState) || GetStates()->m_iShellThrow == a_iState)
        bResult = TTRUE;
    return bResult;
}

inline TBOOL APlayerEntity::IsMoveState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (pStates->m_iIdle == a_iState || pStates->m_iWalk == a_iState || pStates->m_iRun == a_iState || pStates->m_iRunStop == a_iState ||
        pStates->m_iWadeIdle == a_iState || pStates->m_iWade == a_iState || pStates->m_iAltIdle == a_iState || pStates->m_iRestart == a_iState)
        return TTRUE;
    return IsFidgetState(a_iState) == TTRUE;
}

inline TBOOL APlayerEntity::CanClimb()
{
    if (GetClimbStates()->m_iIdle != -1 && (IsMoveState(m_iUnk0C) == TTRUE || GetStates()->m_iFall == m_iUnk0C ||
                                            IsJumpState(m_iUnk0C) == TTRUE || Unk153(m_iUnk0C) == TTRUE))
        return TTRUE;
    return TFALSE;
}

inline TBOOL APlayerEntity::IsRecoilState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (pStates->m_iRecoil1 == a_iState || pStates->m_iRecoil2 == a_iState || pStates->m_iRecoil3 == a_iState || pStates->m_iKnockUp == a_iState ||
        pStates->m_iKnockLand == a_iState || pStates->m_iKnockGetUp == a_iState || pStates->m_iBlownUp == a_iState ||
        pStates->m_iBlownLand == a_iState || pStates->m_iBlownGetUp == a_iState)
        return TTRUE;
    return TFALSE;
}

inline TBOOL APlayerEntity::IsFloatState(TINT a_iState) { return GetStates()->m_iFloat == a_iState; }

inline TBOOL ANotClimbableFunctor::HitIgnorableObject(TUnk7F082750 *a_pObject)
{
    TBOOL bResult = TFALSE;
    if (!((a_pObject->m_iType == 1 || a_pObject->m_iType == 2) && a_pObject->GetOwner()->IsA(&APropClimbable::ms_oClass)))
        bResult = TTRUE;
    return bResult;
}

inline TBOOL AGroundFunctor::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) { return a_rcNormal.y > -g_fMinSlope; }

inline TBOOL ATargetFilter::Accept(ABaseEntity *a_pEntity) { return a_pEntity->Unk7F0C29AC(); }

inline TBOOL AUsableFilter::Accept(ABaseEntity *a_pEntity) { return a_pEntity->Unk7F0C2990(); }

inline TBOOL APlayerFilter::Accept(ABaseEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (a_pEntity != m_pSelf && (a_pEntity->GetFlags() & 0x10))
        bResult = TTRUE;
    return bResult;
}
