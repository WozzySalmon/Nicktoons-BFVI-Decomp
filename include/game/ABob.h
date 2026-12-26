#ifndef GAME_ABOB_H
#define GAME_ABOB_H

#include "game/APlayerEntity.h"

class AModelInstance;

// SpongeBob (0x500 bytes): hits with karate gloves, blows bubbles, and turns
// into a turret in water (ATurretBob). Code in game/ABob.cpp.
class ABob : public APlayerEntity {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Idle = 0,
        STATE_RunStop = 1,
        STATE_Walk = 2,
        STATE_Run = 3,
        STATE_Balance = 4,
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
        STATE_Recoil1 = 23,
        STATE_Recoil2 = 24,
        STATE_Recoil3 = 25,
        STATE_KnockUp = 26,
        STATE_KnockLand = 27,
        STATE_KnockGetUp = 28,
        STATE_BlownUp = 29,
        STATE_BlownLand = 30,
        STATE_BlownGetUp = 31,
        STATE_Die = 32,
        STATE_Dead = 33,
        STATE_Revive = 34,
        STATE_AllDead = 35,
        STATE_Restart = 36,
        STATE_Catapult = 37,
        STATE_CatapultFire = 38,
        STATE_Attack1 = 39,
        STATE_Attack1Hit = 40,
        STATE_Attack1End = 41,
        STATE_Attack2 = 42,
        STATE_Attack2Hit = 43,
        STATE_Attack2End = 44,
        STATE_Attack3 = 45,
        STATE_Attack3Hit = 46,
        STATE_AttackIdle = 47,
        STATE_AttackRun = 48,
        STATE_Shoot = 49,
        STATE_ShootHit = 50,
        STATE_ShootEnd = 51,
        STATE_RunShoot = 52,
        STATE_RunShootHit = 53,
        STATE_RunShootEnd = 54,
        STATE_AirShoot = 55,
        STATE_AirShootHit = 56,
        STATE_AirShootEnd = 57,
        STATE_Pound = 58,
        STATE_PoundFall = 59,
        STATE_PoundLand = 60,
        STATE_ClimbLeft = 61,
        STATE_ClimbRight = 62,
        STATE_ClimbUp = 63,
        STATE_ClimbDown = 64,
        STATE_ClimbIdle = 65,
        STATE_ClimbOff = 66,
        STATE_ClimbDownFrom = 67,
        STATE_ClimbLeap = 68,
        STATE_ClimbLeapFall = 69,
        STATE_Float = 70,
        STATE_QuicksandIdle = 71,
        STATE_QuicksandWalk = 72,
        STATE_QuicksandJump = 73,
        STATE_ShellPickUp = 74,
        STATE_ShellReady = 75,
        STATE_ShellIdle = 76,
        STATE_ShellRun = 77,
        STATE_ShellThrow = 78,
        STATE_ShellDrop = 79,
        STATE_Turret = 80,
        STATE_TurretEnd = 81,
        STATE_TurretThrown = 82,
        STATE_Fidget1 = 83,
        STATE_Fidget2 = 84,
        STATE_Fidget3 = 85,
        STATE_Fidget4 = 86,
        STATE_Use = 87,
        STATE_Unused1 = 88,
        STATE_Unused2 = 89,
        STATE_Block = 90,
        STATE_Celebrate = 91
    };

    // The data of his type (ABaseEntity::GetTypeData).
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "ABob"; not read
        const TCHAR *m_szModel;       // 0x04
        const TCHAR *m_szIcon;        // 0x08
        TFLOAT m_fAttackEndTime;      // 0x0C: how long he keeps his guard up after an attack
        TFLOAT m_fTargetRange;        // 0x10
        TFLOAT m_fTargetMinDot;       // 0x14
        TFLOAT m_fTargetAngle;        // 0x18
        TFLOAT m_fSpecialRange;       // 0x1C
        TFLOAT m_fSpecialMinDot;      // 0x20
        TFLOAT m_fSpecialAngle;       // 0x24
        TFLOAT m_fLungeSpeed;         // 0x28: of the first two attacks
        TFLOAT m_fLungeDrag;          // 0x2C
        TINT m_iDamage;               // 0x30
        TINT m_iRecoil;               // 0x34
        TFLOAT m_fAttackAngle;        // 0x38
        TFLOAT m_fAttackMinDot;       // 0x3C
        TFLOAT m_fAttackHeight;       // 0x40
        TFLOAT m_fAttackRadius;       // 0x44
        TFLOAT m_fLunge3Speed;        // 0x48: and of the third one
        TFLOAT m_fLunge3Drag;         // 0x4C
        TINT m_iDamage3;              // 0x50
        TINT m_iRecoil3;              // 0x54
        TFLOAT m_fAttack3Angle;       // 0x58
        TFLOAT m_fAttack3MinDot;      // 0x5C
        TFLOAT m_fAttack3Height;      // 0x60
        TFLOAT m_fAttack3Radius;      // 0x64
        TFLOAT m_fBubbleSpeed;        // 0x68
        TFLOAT m_fBubbleRiseSpeed;    // 0x6C
        TFLOAT m_fBubbleDeceleration; // 0x70
        TFLOAT m_fBubbleGravity;      // 0x74
        TFLOAT m_fBubbleLifetime;     // 0x78
        TINT m_iBubbleDamage;         // 0x7C
        TFLOAT m_fBubbleRadius;       // 0x80
        TFLOAT m_fSpecialCost;        // 0x84
        TINT m_iBubbleRecoil;         // 0x88
        TFLOAT m_fThrownSpeed;        // 0x8C: hit while he is the turret
        TFLOAT m_fThrownRiseSpeed;    // 0x90
        TFLOAT m_fThrownTime;         // 0x94
        TFLOAT m_fThrownDrag;         // 0x98
        TBOOL m_bAIBlocks;               // 0x9C
        TBOOL m_bAIFightsBack;               // 0xA0
    };

    ABob();
    virtual ~ABob();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void OnDataLoad();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual void ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection);
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual TINT GetCharacter() { return 0; }
    virtual TINT DoesAIFightBack();
    virtual TINT DoesAIBlock();
    virtual TBOOL IsRecoilState(TINT a_iState);
    virtual TFLOAT GetTargetRange();
    virtual const TCHAR *GetIconSection();
    virtual TBOOL CanBeHit(TINT a_iType);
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
    virtual TINT GetNumFidgets();
    virtual TINT GetFidgetState(TINT a_iIndex);
    virtual TBOOL IsFidgetState(TINT a_iState);
    virtual void UpdateAttack(TFLOAT a_fDeltaTime);
    virtual TBOOL IsSpecialState(TINT a_iState);
    virtual TBOOL IsComboState(TINT a_iState);
    virtual TBOOL CanMove();
    virtual TBOOL CanJumpFromState(TINT a_iState);
    virtual TBOOL CanAttackFromState(TINT a_iState);
    virtual TBOOL CanChainFromState(TINT a_iState);
    virtual TBOOL CanUseFromState(TINT a_iState);
    virtual TBOOL CanSwapFromState(TINT a_iState);
    virtual TBOOL CanClimbFromState(TINT a_iState);

    void UpdateTurret();
    void ShowGloves(TBOOL a_bShow);
    // Puts them on his hands.
    void UpdateGloves();

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    TINT m_iLeftHandNode;          // 0x4E0
    TINT m_iRightHandNode;         // 0x4E4
    TINT m_iBubbleNode;            // 0x4E8
    AModelInstance *m_pLeftGlove;  // 0x4EC
    AModelInstance *m_pRightGlove; // 0x4F0
    ABaseEntity *m_pTurret;        // 0x4F4: the turret he is, or TNULL
    TFLOAT m_fAttackEndTime;       // 0x4F8: -1.0f when he isn't attacking
};

inline const ABob::Data *ABob::GetData() const { return (const Data *)GetTypeData(); }

#endif
