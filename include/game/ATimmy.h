#ifndef GAME_ATIMMY_H
#define GAME_ATIMMY_H

#include "game/AFairy.h"
#include "game/APlayerEntity.h"

class AModelInstance;

// Timmy Turner (0x500 bytes): hits with a mallet that is Cosmo, and Wanda
// shoots stars for him. Code in game/ATimmy.cpp.
class ATimmy : public APlayerEntity {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Idle = 0,
        STATE_Walk = 1,
        STATE_Run = 2,
        STATE_Balance = 3,
        STATE_RunStop = 4,
        STATE_Bounce = 5,
        STATE_BounceFall = 6,
        STATE_Jump = 7,
        STATE_JumpFall = 8,
        STATE_JumpLand = 9,
        STATE_RunBounce = 10,
        STATE_RunBounceFall = 11,
        STATE_RunJump = 12,
        STATE_RunJumpFall = 13,
        STATE_RunJumpLand = 14,
        STATE_DoubleJump = 15,
        STATE_DoubleJumpFall = 16,
        STATE_DoubleJumpLand = 17,
        STATE_RunDoubleJump = 18,
        STATE_RunDoubleJumpFall = 19,
        STATE_RunDoubleJumpLand = 20,
        STATE_Fall = 21,
        STATE_FallLand = 22,
        STATE_Special = 23,
        STATE_Attack1 = 24,
        STATE_Attack1Hit = 25,
        STATE_Attack1End = 26,
        STATE_Attack2 = 27,
        STATE_Attack2Hit = 28,
        STATE_Attack2End = 29,
        STATE_Attack3 = 30,
        STATE_Attack3Hit = 31,
        STATE_AttackIdle = 32,
        STATE_AttackRun = 33,
        STATE_Recoil1 = 34,
        STATE_Recoil2 = 35,
        STATE_Recoil3 = 36,
        STATE_KnockUp = 37,
        STATE_KnockLand = 38,
        STATE_KnockGetUp = 39,
        STATE_BlownUp = 40,
        STATE_BlownGetUp = 42,
        STATE_Die = 43,
        STATE_Dead = 44,
        STATE_Revive = 45,
        STATE_AllDead = 46,
        STATE_Restart = 47,
        STATE_Catapult = 48,
        STATE_CatapultFire = 49,
        STATE_Pound = 50,
        STATE_PoundFall = 51,
        STATE_PoundLand = 52,
        STATE_ClimbLeft = 53,
        STATE_ClimbRight = 54,
        STATE_ClimbUp = 55,
        STATE_ClimbDown = 56,
        STATE_ClimbIdle = 57,
        STATE_ClimbOff = 58,
        STATE_ClimbDownFrom = 59,
        STATE_ClimbLeap = 60,
        STATE_ClimbLeapFall = 61,
        STATE_Float = 62,
        STATE_QuicksandIdle = 63,
        STATE_QuicksandWalk = 64,
        STATE_QuicksandJump = 65,
        STATE_ShellPickUp = 66,
        STATE_ShellReady = 67,
        STATE_ShellIdle = 68,
        STATE_ShellRun = 69,
        STATE_ShellThrow = 70,
        STATE_ShellDrop = 71,
        STATE_Use = 72,
        STATE_Unused1 = 73,
        STATE_Unused2 = 74,
        STATE_Block = 75,
        STATE_Celebrate = 76
    };

    typedef AFairy::Data Data;

    ATimmy();
    virtual ~ATimmy();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual TINT GetCharacter() { return 5; }
    virtual TINT DoesAIFightBack();
    virtual TINT DoesAIBlock();
    virtual void SetInDeathZone(TBOOL a_bInDeathZone);
    virtual TFLOAT GetTargetRange();
    virtual const TCHAR *GetIconSection();
    virtual const States *GetStates();
    virtual TFLOAT GetTargetMinDot();
    virtual TFLOAT GetTargetAngle();
    virtual TFLOAT GetSpecialRange();
    virtual TFLOAT GetSpecialMinDot();
    virtual TFLOAT GetSpecialAngle();
    virtual const ClimbStates *GetClimbStates();
    virtual TINT Unk103() { return 1; }
    virtual TINT GetSpecialState();
    virtual TFLOAT GetSpecialCost();
    virtual TINT GetFirstAttackState();
    virtual TINT GetNextAttackState(TINT a_iState);
    virtual TINT GetNumFidgets() { return 0; }
    virtual TINT GetFidgetState(TINT a_iIndex) { return -1; }
    virtual TBOOL IsFidgetState(TINT a_iState) { return TFALSE; }
    virtual void UpdateAttack(TFLOAT a_fDeltaTime);
    virtual TBOOL IsComboState(TINT a_iState);
    virtual TBOOL CanJumpFromState(TINT a_iState);
    virtual TBOOL CanUseSpecial();
    virtual TBOOL CanAttackFromState(TINT a_iState);
    virtual TBOOL CanChainFromState(TINT a_iState);
    virtual TBOOL CanUseFromState(TINT a_iState);
    virtual TBOOL CanSwapFromState(TINT a_iState);
    virtual TBOOL CanClimbFromState(TINT a_iState);
    virtual void ResetMotor(TBOOL a_bSetRespawnPoint);

    // Does he hold the mallet in this state?
    TBOOL IsMalletState(TINT a_iState);
    // Puts it in his hand.
    void UpdateMallet();

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    AFairy *m_pCosmo;          // 0x4E0
    AFairy *m_pWanda;          // 0x4E4
    AModelInstance *m_pMallet; // 0x4E8
    TINT m_iMalletNode;        // 0x4EC
    TFLOAT m_fAttackEndTime;   // 0x4F0: -1.0f when he isn't attacking
};

inline const ATimmy::Data *ATimmy::GetData() const { return (const Data *)GetTypeData(); }

#endif
