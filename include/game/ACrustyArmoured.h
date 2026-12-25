#ifndef GAME_ACRUSTYARMOURED_H
#define GAME_ACRUSTYARMOURED_H

#include "game/AEnemy.h"

class AModelInstance;
class APropCrustyShell;
class AProjectileCrustyBoomerang;
struct ACrustyArmouredData;

// A crab that hides under a shell, and looks for another one when it loses it
// (0x250 bytes). Code in game/ACrustyArmoured.cpp.
class ACrustyArmoured : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Hide = 19,
        STATE_Appear = 20,
        STATE_JumpStart = 21,
        STATE_Jump = 22,
        STATE_JumpLand = 23,
        STATE_Throw = 24,
        STATE_ThrowEnd = 25,
        STATE_ThrowRecover = 26,
        STATE_PickUpStart = 28,
        STATE_PickUp = 29,
        STATE_PickUpEnd = 30,
        STATE_ChargeStart = 31,
        STATE_Charge = 32,
        STATE_ChargeLand = 33
    };

    ACrustyArmoured();
    virtual ~ACrustyArmoured();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void OnDataLoad();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TVector4 GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity);
    virtual void PreRenderUpdate();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetRecoilFactor();
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bHidden);
    virtual TINT GetMaxTasks();
    virtual void TakeDamage(TINT a_iDamage);
    virtual void InitAppearState();
    virtual TBOOL UpdateAppearState(TFLOAT a_fDeltaTime);
    virtual void UpdateTurnState(TFLOAT a_fDeltaTime);
    virtual TBOOL StartJump(const TVector4 &a_rcTarget, TBOOL a_bNoMotor);
    virtual TFLOAT GetJumpSpeed();
    virtual TFLOAT GetJumpMin();
    virtual TFLOAT GetJumpMax();
    virtual TFLOAT GetJumpExtra();
    virtual TBOOL Unk112(ABaseEntity *a_pEntity);
    virtual void CheckAttackCollision();
    virtual TFLOAT GetWidthScale();
    virtual TBOOL CanJumpAnyway(TVector4 &a_rvGoal, TINT a_iResult);
    virtual void ResetBadJumps();

    // For its boomerang and its shell.
    TFLOAT GetBoomerangSide();
    TFLOAT GetBoomerangTurnSpeed();
    TFLOAT GetBoomerangSpin();
    TFLOAT GetBoomerangMaxSpeed();
    TFLOAT GetBoomerangHeight();
    TFLOAT GetBoomerangMinSpeed();
    TINT GetShellDamage();
    TINT GetShellRecoil();
    TFLOAT GetShellRadius();

    // The shells, kept for all crabs.
    static void CreateShells(TINT a_iNumCrabs);
    static void DestroyShells();
    static APropCrustyShell *GetFreeShell();

    void ThrowBoomerang();
    // Chooses the closest shell it can see.
    void FindShell();
    TBOOL UpdatePickUpState();
    // Gives up the shell it is on its way to.
    void ForgetShell();
    void FindOtherShell();

    TBOOL HasTargetShell() const TSTRIPPED;
    ACrustyArmouredData *GetData() const TSTRIPPED;

    static APropCrustyShell **ms_ppShells;
    static TINT ms_iNumShells;

    TINT m_iShellHealth;                    // 0x1F0
    TBOOL m_bHiding;                        // 0x1F4: it waits under its shell
    TINT m_iUnused1F8;                         // 0x1F8
    APropCrustyShell *m_pShell;             // 0x1FC: the one it wears
    APropCrustyShell *m_pTargetShell;       // 0x200: the one it goes to
    TBOOL m_bLostShell;                     // 0x204: it charges
    TUINT8 m_aUnk208[0x28];
    AModelInstance *m_pEyes;                // 0x230
    TINT m_iArmNode;                        // 0x234
    TINT m_iShellNode;                      // 0x238
    AProjectileCrustyBoomerang *m_pBoomerang; // 0x23C
    TFLOAT m_fShellTimer;                   // 0x240: until it looks for a shell
    TINT16 m_iLookAnim;                     // 0x244: of the eyes
    TINT m_iNumBadJumps;                    // 0x248: jumps it couldn't do lately
    TFLOAT m_fBadJumpTimer;                 // 0x24C: until they are forgotten
};

inline TBOOL ACrustyArmoured::HasTargetShell() const { return m_pTargetShell != TNULL; }

inline ACrustyArmouredData *ACrustyArmoured::GetData() const { return (ACrustyArmouredData *)GetTypeData(); }

#endif
