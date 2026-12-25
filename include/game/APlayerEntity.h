#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ACharEntity.h"
#include "game/AFXCompositionInstance.h"
#include "game/AShadow.h"
#include "game/APlayerSettings.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"

class APropClimbable;
class APropCrustyShell;
class TTRB;
class APlayer;

// A character that a player or the AI plays (0x4E0 bytes, abstract): it walks,
// jumps, climbs, attacks, throws shells, sits in catapults and gets hurt. The
// characters are its derived classes, which have the states' numbers. Code in
// game/APlayerEntity.cpp.
class APlayerEntity : public ACharEntity {
    TDECLARE_CLASS();

public:
    // The numbers of a character's states, in the order it has them.
    struct States {
        TINT m_iIdle;            // 0x00
        TINT m_iWalk;            // 0x04
        TINT m_iRun;             // 0x08
        TINT m_iRunStop;         // 0x0C
        TINT m_iBalance;         // 0x10: where packet 31 says so
        TINT m_iJump;            // 0x14
        TINT m_iJumpFall;        // 0x18
        TINT m_iJumpLand;        // 0x1C
        TINT m_iRunJump;         // 0x20
        TINT m_iRunJumpFall;     // 0x24
        TINT m_iRunJumpLand;     // 0x28
        TINT m_iDoubleJump;      // 0x2C
        TINT m_iDoubleJumpFall;  // 0x30
        TINT m_iDoubleJumpLand;  // 0x34
        TINT m_iRunDoubleJump;     // 0x38
        TINT m_iRunDoubleJumpFall; // 0x3C
        TINT m_iRunDoubleJumpLand; // 0x40
        TINT m_iPound;           // 0x44: the attack on the ground below
        TINT m_iPoundFall;       // 0x48
        TINT m_iPoundLand;       // 0x4C
        TINT m_iBounce;          // 0x50: thrown up by something (packet 15)
        TINT m_iBounceFall;      // 0x54
        TINT m_iRunBounce;       // 0x58
        TINT m_iRunBounceFall;   // 0x5C
        TINT m_iFall;            // 0x60
        TINT m_iFallLand;        // 0x64
        TINT m_iCatapult;        // 0x68: in one
        TINT m_iCatapultFire;    // 0x6C
        TINT m_iRecoil1;         // 0x70
        TINT m_iRecoil2;         // 0x74
        TINT m_iRecoil3;         // 0x78
        TINT m_iKnockUp;         // 0x7C: thrown up by recoil 4
        TINT m_iKnockLand;       // 0x80
        TINT m_iKnockGetUp;      // 0x84
        TINT m_iBlownUp;         // 0x88: by recoil 5
        TINT m_iBlownLand;       // 0x8C
        TINT m_iBlownGetUp;      // 0x90
        TINT m_iDie;             // 0x94
        TINT m_iDead;            // 0x98
        TINT m_iRevive;          // 0x9C
        TINT m_iAllDead;         // 0xA0
        TINT m_iRestart;         // 0xA4: at the last checkpoint
        TINT m_iFloat;           // 0xA8: carried by the wind
        TINT m_iQuicksandIdle;   // 0xAC: where packet 27 says so
        TINT m_iQuicksandWalk;   // 0xB0
        TINT m_iQuicksandJump;   // 0xB4
        TINT m_iShellPickUp;     // 0xB8
        TINT m_iShellReady;      // 0xBC
        TINT m_iShellIdle;       // 0xC0
        TINT m_iShellRun;        // 0xC4
        TINT m_iShellThrow;      // 0xC8
        TINT m_iShellDrop;       // 0xCC
        TINT m_iVibrate;           // 0xD0
        TINT m_iUse;             // 0xD4: a switch or a lever
        TINT m_iUnusedD8;           // 0xD8
        TINT m_iUnusedDC;           // 0xDC
        TINT m_iCelebrate;       // 0xE0
    };

    // And of those for climbing.
    struct ClimbStates {
        TINT m_iIdle;       // 0x00: -1 for a character that can't climb
        TINT m_iLeft;       // 0x04
        TINT m_iRight;      // 0x08
        TINT m_iUp;         // 0x0C
        TINT m_iDown;       // 0x10
        TINT m_iClimbDown;  // 0x14: from the edge above
        TINT m_iClimbOff;   // 0x18: onto it
        TINT m_iLeap;       // 0x1C: up along the wall
        TINT m_iLeapFall;   // 0x20
    };

    // m_uiButtons: those that are down since they were used
    enum {
        BUTTON_Jump = 0x1,
        BUTTON_Special = 0x2,
        BUTTON_Attack = 0x4,
        BUTTON_Use = 0x8,
        BUTTON_Swap = 0x10
    };

    // The actions of the input manager
    enum {
        ACTION_Swap = 11,
        ACTION_Jump = 12,
        ACTION_Special = 13,
        ACTION_Attack = 14,
        ACTION_Use = 15
    };

    // m_uiPlayerFlags
    enum {
        FLAG_NoRespawnPoint = 0x1,  // where it is now isn't a place to respawn
        FLAG_Attacking = 0x2,
        FLAG_NextAttack = 0x4,      // go on with the combo
        FLAG_HasHit = 0x8,          // its last attack hit something
        FLAG_AtWall = 0x10,
        FLAG_CanDoubleJump = 0x20,  // out of a recoil
        FLAG_InWind = 0x40,
        FLAG_InBobbingWind = 0x80,
        FLAG_InQuicksand = 0x100,
        FLAG_Balancing = 0x200,
        FLAG_HintAnimation = 0x400, // the hint's animation is playing
        FLAG_HintDone = 0x800,
        FLAG_Light = 0x1000,        // the light ones in the wind?
        FLAG_Bounced = 0x2000
    };

    // m_uiZoneFlags: set by the zones each frame
    enum {
        ZONEFLAG_Walk = 0x1,  // it can't run
        ZONEFLAG_NoJump = 0x2
    };

    APlayerEntity();
    virtual ~APlayerEntity();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void OnDataLoad();
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void PreRenderUpdate();
    virtual TFLOAT GetStepUpHeight();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual void StartStatesForTask(TINT a_eTask);
    virtual void HandleTaskFailed(TINT a_eTask);
    virtual void HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone);
    virtual void ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection);
    virtual void OnRecoil(TINT a_iRecoil);
    virtual TBOOL CanHit(ABaseEntity *a_pEntity);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual TVector4 GetDesiredFacing();
    virtual const TurnSettings *GetTurnSettings();
    virtual TBOOL UpdateKnock(TFLOAT a_fDeltaTime);
    virtual void AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage);
    virtual void InitIdleState();
    virtual void InitMoveState();
    virtual TBOOL UpdateMoveState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);

    // Which character it is.
    virtual TINT GetCharacter();
    // Gives it to a player, or with TNULL to the AI.
    virtual void SetPlayer(APlayer *a_pEntry, TBOOL a_bEndSuit);
    // Caught by the savage cabbage.
    virtual TBOOL IsTrapped();
    // Does its player push buttons to get free?
    virtual TBOOL IsStruggling();
    virtual void Teleport(const TVector4 &a_rcPosition);
    virtual TINT DoesAIFightBack();
    virtual TINT DoesAIBlock();
    // It fell into a death zone, or it is back.
    virtual void SetInDeathZone(TBOOL a_bInDeathZone);
    // The level goes on from the last checkpoint.
    virtual void Restart();
    // The kinds of states.
    virtual TBOOL IsRecoilState(TINT a_iState);
    // How many special attacks it has energy for.
    virtual TINT GetNumSpecials();
    virtual TFLOAT GetTargetRange() = 0;
    // The texture section of its icon (ALocationIcon).
    virtual const TCHAR *GetIconSection() = 0;
    virtual TINT GetLostSound();
    // Can it be hit (by a_iType) now?
    virtual TBOOL CanBeHit(TINT a_iType);
    virtual const States *GetStates() = 0;
    // How it looks for a target: the smallest dot product with where it faces
    // and an angle up or down. The second three are for the special attack.
    virtual TFLOAT GetTargetMinDot() = 0;
    virtual TFLOAT GetTargetAngle() = 0;
    virtual TFLOAT GetSpecialRange() = 0;
    virtual TFLOAT GetSpecialMinDot() = 0;
    virtual TFLOAT GetSpecialAngle() = 0;
    virtual const ClimbStates *GetClimbStates() = 0;
    virtual TINT Unk102();
    virtual TINT Unk103();
    virtual TINT GetSpecialState() = 0;
    // How much energy it takes.
    virtual TFLOAT GetSpecialCost() = 0;
    // The first state of its combo, and the one after a_iState.
    virtual TINT GetFirstAttackState() = 0;
    virtual TINT GetNextAttackState(TINT a_iState);
    // The states for when it stands around.
    virtual TINT GetNumFidgets() = 0;
    virtual TINT GetFidgetState(TINT a_iIndex) = 0;
    virtual TBOOL IsFidgetState(TINT a_iState) = 0;
    // The parts of the tick.
    virtual void UpdateMovement(TFLOAT a_fDeltaTime);
    virtual void UpdateCatapult(TFLOAT a_fDeltaTime);
    virtual void UpdateClimbing(TFLOAT a_fDeltaTime);
    virtual void UpdateJumping(TFLOAT a_fDeltaTime);
    virtual void Unk115(TFLOAT a_fDeltaTime);
    virtual void UpdateAttack(TFLOAT a_fDeltaTime);
    virtual void UpdateUse(TFLOAT a_fDeltaTime);
    virtual void UpdateSwap(TFLOAT a_fDeltaTime);
    virtual void UpdateDeath(TFLOAT a_fDeltaTime);
    virtual void UpdateEnergyUse(TFLOAT a_fDeltaTime);
    virtual void UpdateFidget(TFLOAT a_fDeltaTime);
    virtual void UpdatePound(TFLOAT a_fDeltaTime);
    virtual void UpdateFloating(TFLOAT a_fDeltaTime);
    virtual void UpdateShell(TFLOAT a_fDeltaTime);
    // The state for where it is and what the stick does.
    virtual TINT GetMoveState();
    virtual TBOOL IsMoveState(TINT a_iState);
    // Any attack.
    virtual TBOOL IsAttackState(TINT a_iState);
    virtual TBOOL IsSpecialState(TINT a_iState);
    virtual TBOOL IsComboState(TINT a_iState);
    // Whether it can't be caught in this state.
    virtual TBOOL IsJumpState(TINT a_iState);
    virtual TBOOL IsPoundState(TINT a_iState);
    // Finds m_pTarget.
    virtual void FindTarget(TFLOAT a_fRange, TFLOAT a_fMinDot, TFLOAT a_fAngle);
    // Where it attacks (level), and where it aims.
    virtual TVector4 GetAttackDirection();
    virtual TVector4 GetAimDirection();
    // Finds m_pUsable.
    virtual void FindUsable();
    // Returns how many things it hit.
    virtual TINT Attack(TFLOAT a_fAngle, TINT a_iMessage, TINT a_iAttackType, TFLOAT a_fMinDot, TFLOAT a_fRadius, TFLOAT a_fHeight,
                        TINT a_iDamage, TINT a_iRecoil);
    // The one its player would change to.
    virtual APlayerEntity *FindOtherCharacter();
    virtual TBOOL CanMove();
    virtual TBOOL CanJump();
    virtual TBOOL CanBounce();
    virtual TBOOL CanJumpFromState(TINT a_iState);
    virtual TBOOL CanDoubleJump();
    virtual TBOOL CanAttack();
    virtual TBOOL CanUseSpecial();
    virtual TBOOL CanAttackFromState(TINT a_iState);
    virtual TBOOL CanGoOnAttacking();
    virtual TBOOL CanChainFromState(TINT a_iState);
    virtual TBOOL CanUse();
    virtual TBOOL CanUseFromState(TINT a_iState);
    virtual TBOOL CanSwap();
    virtual TBOOL CanSwapFromState(TINT a_iState);
    virtual TBOOL CanClimb();
    virtual TBOOL CanClimbFromState(TINT a_iState);
    virtual TBOOL CanPound();
    virtual void InitCowerState();
    virtual TBOOL UpdateCowerState();
    virtual TBOOL IsFloatState(TINT a_iState);
    // After a teleport.
    virtual void ResetMotor(TBOOL a_bSetRespawnPoint);

    // Load and free ms_pTRB.
    static void InitialiseStatic();
    static void DeinitialiseStatic();

    // How the AI plays it from now on (APlayerBehaviour's m_eForced), or
    // FORCED_None for the player again.
    void SetForced(TINT a_eForced);
    void SetTrapped(TBOOL a_bTrapped);
    void SetTrapped(TBOOL a_bTrapped, TFLOAT a_fTime);
    // Is it played, or not in the wind?
    TBOOL IsPlayedOrFloating();
    void UpdateShadow();
    // Moves a_rvPosition to a place near it where there is room.
    void FindFreePosition(TVector4 &a_rvPosition);
    TBOOL CanClimbOn(ABaseEntity *a_pEntity, const TVector4 &a_rcNormal);
    void UpdateAICombo(TFLOAT a_fDeltaTime);
    TINT GetClimbState();
    // Adds where the stick points, seen from the camera.
    void GetStickDirection(TVector4 &a_rvDirection);
    void UpdateButtons();
    TBOOL UpdateTrapped(TFLOAT a_fDeltaTime);
    void InitCelebrateState();
    TBOOL UpdateCelebrateState();
    void InitUseState();
    TBOOL UpdateUseState();
    void InitHintState();
    TBOOL UpdateHintState(TFLOAT a_fDeltaTime);
    // Is there an enemy it has blown up close to it?
    TBOOL HasBlownUpEnemy(TFLOAT a_fAngle, TFLOAT a_fMinDot, TFLOAT a_fRange, TFLOAT a_fHeight);
    void Lunge(TFLOAT a_fTime, TFLOAT a_fSpeed, TFLOAT a_fDrag);
    // Teleports it to its player when it is out of sight for too long.
    void UpdateLost(TFLOAT a_fDeltaTime);
    // The nodes of the AI network near it can't be used any more.
    void MarkNearNodes();
    TBOOL TeleportTo(APlayerEntity *a_pOther, TBOOL a_bOnGround);
    TBOOL TryTeleport(const TVector4 &a_rcPosition, TBOOL a_bOnGround, TBOOL a_bFindGround);
    const TVector4 &GetFacing();
    void StopMoving();
    void Vibrate(TINT a_iKind);
    TFLOAT GetSpeedFactor();
    TINT GetAttackAction();
    TINT GetSpecialAction();
    TVector4 GetRecoilVelocity();
    TFLOAT GetRecoilTime();

    TBOOL HasPlayerFlag(TUINT a_uiFlag) const TSTRIPPED;
    TBOOL HasZoneFlag(TUINT a_uiFlag) const TSTRIPPED;
    // More kinds of states.
    TBOOL IsCatapultState(TINT a_iState) TSTRIPPED;
    // Is it in one now?
    TBOOL IsInCatapult() TSTRIPPED;
    TBOOL IsDeadState(TINT a_iState) TSTRIPPED;
    TBOOL IsClimbState(TINT a_iState) TSTRIPPED;
    TBOOL IsDead98State() TSTRIPPED;
    // Something else moves it from now on (APropWalkTo).
    void StartMoved(TBOOL a_bWalk) TSTRIPPED;
    void StopMoved() TSTRIPPED;
    void SetRespawnPoint(const TVector4 &a_rcPosition) TSTRIPPED;

    // What all characters share.
    static APlayerSettings *ms_pData;
    static TTRB *ms_pPlayerTRB;
    // How it turns, from the settings: while it attacks, else, and in the wind.
    static TurnSettings ms_oAttackTurnSettings;
    static TurnSettings ms_oTurnSettings;
    static TurnSettings ms_oFloatTurnSettings;

    TFLOAT m_fStateLength;       // 0x170: of the fidget or of using something
    TUINT m_uiButtons;           // 0x174
    ABaseEntity *m_pShell;       // 0x178: the shell it carries
    AShadow m_oShadow;      // 0x180
    APlayer *m_pEntry; // 0x1B0: its player, or TNULL
    ABaseEntity *m_pTarget;      // 0x1B4
    ABaseEntity *m_pUsable;      // 0x1B8: what it can use, or the catapult it is in
    TUINT m_uiPlayerFlags;       // 0x1BC
    TINT m_iAttackState;         // 0x1C0
    TINT8 m_iNumAttacks;         // 0x1C4: in this combo
    TFLOAT m_fFallTime;          // 0x1C8
    TVector4 m_vClimbNormal;     // 0x1D0: of what it climbs
    ABaseEntity *m_pClimbable;   // 0x1E0: what it climbs
    TVector4 m_vRespawnPoint;    // 0x1F0
    TBOOL m_bInDeathZone;        // 0x200
    TUINT m_uiZoneFlags;         // 0x204
    TBOOL m_bTrapped;            // 0x208
    TFLOAT m_fFidgetTime;        // 0x20C: until it does something
    TFLOAT m_fRunTime;           // 0x210
    TINT m_iHandNode;            // 0x214
    TINT m_iShellNode;           // 0x218
    TVector2 m_vTilt;            // 0x21C: in the wind
    TFLOAT m_fBobTime;           // 0x224
    TFLOAT m_fLostTime;          // 0x228
    TFLOAT m_fTeleportDelay;     // 0x22C
    TFLOAT m_fTrapTime;          // 0x230
    AFXCompositionInstance m_oTrapFX;       // 0x240
    AFXCompositionInstance m_oSmallLeavesFX; // 0x310
    AFXCompositionInstance m_oLargeLeavesFX; // 0x3E0
    TBOOL m_bMoved;              // 0x4B0: something else moves it (APropWalkTo)
    TBOOL m_bMovedWalking;       // 0x4B4
    TFLOAT m_fBounceSpeed;       // 0x4B8
    TFLOAT m_fHintTime;          // 0x4BC
    TINT m_iHintAnimation;       // 0x4C0
    TVector2 m_vLastStick;       // 0x4C4
    TVector4 m_vStartPosition;   // 0x4D0
};

inline TBOOL APlayerEntity::HasPlayerFlag(TUINT a_uiFlag) const { return (m_uiPlayerFlags & a_uiFlag) != 0; }
inline TBOOL APlayerEntity::HasZoneFlag(TUINT a_uiFlag) const { return (m_uiZoneFlags & a_uiFlag) != 0; }

inline void APlayerEntity::StartMoved(TBOOL a_bWalk)
{
    m_bMoved = TTRUE;
    m_bMovedWalking = a_bWalk;
}

inline void APlayerEntity::StopMoved()
{
    m_bMoved = TFALSE;
    m_bMovedWalking = TFALSE;
}

inline void APlayerEntity::SetRespawnPoint(const TVector4 &a_rcPosition) { m_vRespawnPoint = a_rcPosition; }

inline TBOOL APlayerEntity::IsCatapultState(TINT a_iState)
{
    const States *pStates = GetStates();
    TBOOL bIn = TFALSE;
    if (pStates->m_iCatapult == a_iState || pStates->m_iCatapultFire == a_iState)
        bIn = TTRUE;
    return bIn;
}

inline TBOOL APlayerEntity::IsInCatapult()
{
    const States *pStates = GetStates();
    TINT iState = m_iEntityState;
    TBOOL bIn = TFALSE;
    if (pStates->m_iCatapult == iState || pStates->m_iCatapultFire == iState)
        bIn = TTRUE;
    return bIn;
}

inline TBOOL APlayerEntity::IsDead98State()
{
    TINT iState = m_iEntityState;
    return iState == GetStates()->m_iDead;
}

inline TBOOL APlayerEntity::IsDeadState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (pStates->m_iDie == a_iState || pStates->m_iDead == a_iState || pStates->m_iRevive == a_iState || pStates->m_iAllDead == a_iState)
        return TTRUE;
    return TFALSE;
}

inline TBOOL APlayerEntity::IsClimbState(TINT a_iState)
{
    const ClimbStates *pStates = GetClimbStates();
    if (pStates->m_iIdle == a_iState || pStates->m_iLeft == a_iState || pStates->m_iRight == a_iState || pStates->m_iUp == a_iState ||
        pStates->m_iDown == a_iState || pStates->m_iClimbDown == a_iState || pStates->m_iClimbOff == a_iState ||
        pStates->m_iLeap == a_iState || pStates->m_iLeapFall == a_iState)
        return TTRUE;
    return TFALSE;
}

// The original emits these in this order in APlayerEntity.cpp.
inline TINT APlayerEntity::GetCharacter() { return -1; }
inline TBOOL APlayerEntity::IsTrapped() { return m_bTrapped; }
inline TINT APlayerEntity::DoesAIFightBack() { return 0; }
inline TINT APlayerEntity::DoesAIBlock() { return 0; }
inline TINT APlayerEntity::Unk102() { return -1; }
inline TINT APlayerEntity::Unk103() { return 0; }
inline TINT APlayerEntity::GetNextAttackState(TINT a_iState) { return -1; }
inline TBOOL APlayerEntity::IsSpecialState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::IsComboState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::CanJumpFromState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::CanAttackFromState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::CanChainFromState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::CanUseFromState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::CanSwapFromState(TINT a_iState) { return TFALSE; }
inline TBOOL APlayerEntity::CanClimbFromState(TINT a_iState) { return TFALSE; }
inline void APlayerEntity::InitCowerState() {}
inline TBOOL APlayerEntity::UpdateCowerState() { return TTRUE; }
inline TFLOAT APlayerEntity::GetStepUpHeight() { return ms_pData->m_fStepUpHeight; }

inline TBOOL APlayerEntity::IsAttackState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (IsComboState(a_iState) || IsSpecialState(a_iState) || GetStates()->m_iShellThrow == a_iState)
        bResult = TTRUE;
    return bResult;
}

inline TBOOL APlayerEntity::IsMoveState(TINT a_iState)
{
    const States *pStates = GetStates();
    if (pStates->m_iIdle == a_iState || pStates->m_iWalk == a_iState || pStates->m_iRun == a_iState || pStates->m_iRunStop == a_iState ||
        pStates->m_iQuicksandIdle == a_iState || pStates->m_iQuicksandWalk == a_iState || pStates->m_iBalance == a_iState || pStates->m_iRestart == a_iState)
        return TTRUE;
    return IsFidgetState(a_iState) == TTRUE;
}

inline TBOOL APlayerEntity::CanClimb()
{
    if (GetClimbStates()->m_iIdle != -1 && (IsMoveState(m_iEntityState) == TTRUE || GetStates()->m_iFall == m_iEntityState ||
                                            IsJumpState(m_iEntityState) == TTRUE || CanClimbFromState(m_iEntityState) == TTRUE))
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

#endif
