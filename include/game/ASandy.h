#ifndef GAME_ASANDY_H
#define GAME_ASANDY_H

#include "game/APlayerEntity.h"

class AModelInstance;

// Sandy Cheeks (0x500 bytes): hits with karate gloves, and throws stars. Code
// in game/ASandy.cpp.
class ASandy : public APlayerEntity {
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
        STATE_Attack1 = 23,
        STATE_Attack1Hit = 24,
        STATE_Attack1End = 25,
        STATE_Attack2 = 26,
        STATE_Attack2Hit = 27,
        STATE_Attack2End = 28,
        STATE_Attack3 = 29,
        STATE_Attack3Hit = 30,
        STATE_AttackIdle = 31,
        STATE_AttackRun = 32,
        STATE_Shoot = 33,
        STATE_ShootHit = 34,
        STATE_ShootEnd = 35,
        STATE_RunShoot = 36,
        STATE_RunShootHit = 37,
        STATE_RunShootEnd = 38,
        STATE_AirShoot = 39,
        STATE_AirShootHit = 40,
        STATE_AirShootEnd = 41,
        STATE_Recoil1 = 42,
        STATE_Recoil2 = 43,
        STATE_Recoil3 = 44,
        STATE_KnockUp = 45,
        STATE_KnockLand = 46,
        STATE_KnockGetUp = 47,
        STATE_BlownUp = 48,
        STATE_BlownGetUp = 50,
        STATE_Die = 51,
        STATE_Dead = 52,
        STATE_Revive = 53,
        STATE_AllDead = 54,
        STATE_Restart = 55,
        STATE_Catapult = 56,
        STATE_CatapultFire = 57,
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
        STATE_Use = 80,
        STATE_LightFloat = 83,
        STATE_Celebrate = 86,
        STATE_Fidget1 = 87,
        STATE_Fidget2 = 88
    };

    // The data of her type (ABaseEntity::GetTypeData).
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "ASandy"; not read
        const TCHAR *m_szModel;     // 0x04
        const TCHAR *m_szSuitModel; // 0x08: for the type with the diving suit
        const TCHAR *m_szIcon;      // 0x0C
        TFLOAT m_fVisualRange;      // 0x10
        TFLOAT m_fAttackEndTime;    // 0x14: how long she keeps her guard up after an attack
        TFLOAT m_fTargetRange;      // 0x18
        TFLOAT m_fTargetMinDot;     // 0x1C
        TFLOAT m_fTargetAngle;      // 0x20
        TFLOAT m_fSpecialRange;     // 0x24
        TFLOAT m_fSpecialMinDot;    // 0x28
        TFLOAT m_fSpecialAngle;     // 0x2C
        TFLOAT m_fLungeSpeed;       // 0x30: of the first two attacks
        TFLOAT m_fLungeDrag;        // 0x34
        TINT m_iDamage;             // 0x38
        TINT m_iRecoil;             // 0x3C
        TFLOAT m_fAttackAngle;      // 0x40
        TFLOAT m_fAttackMinDot;     // 0x44
        TFLOAT m_fAttackHeight;     // 0x48
        TFLOAT m_fAttackRadius;     // 0x4C
        TFLOAT m_fLunge3Speed;      // 0x50: and of the third one
        TFLOAT m_fLunge3Drag;       // 0x54
        TINT m_iDamage3;            // 0x58
        TINT m_iRecoil3;            // 0x5C
        TFLOAT m_fAttack3Angle;     // 0x60
        TFLOAT m_fAttack3MinDot;    // 0x64
        TFLOAT m_fAttack3Height;    // 0x68
        TFLOAT m_fAttack3Radius;    // 0x6C
        TFLOAT m_fStarSpeed;        // 0x70
        TFLOAT m_fStarDeceleration; // 0x74
        TFLOAT m_fStarGravity;      // 0x78
        TFLOAT m_fStarLifetime;     // 0x7C
        TINT m_iStarDamage;         // 0x80
        TFLOAT m_fSpecialCost;      // 0x84
        TINT m_iStarRecoil;         // 0x88
        TBOOL m_bAIBlocks;             // 0x8C
        TBOOL m_bAIFightsBack;             // 0x90
    };

    ASandy();
    virtual ~ASandy();

    virtual void Create();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TINT GetCharacter() { return 3; }
    virtual TINT DoesAIFightBack();
    virtual TINT DoesAIBlock();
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
    virtual TINT GetNumFidgets();
    virtual TINT GetFidgetState(TINT a_iIndex);
    virtual TBOOL IsFidgetState(TINT a_iState);
    virtual void UpdateAttack(TFLOAT a_fDeltaTime);
    virtual TBOOL IsSpecialState(TINT a_iState);
    virtual TBOOL IsComboState(TINT a_iState);
    virtual TBOOL CanJumpFromState(TINT a_iState);
    virtual TBOOL CanDoubleJump();
    virtual TBOOL CanAttackFromState(TINT a_iState);
    virtual TBOOL CanChainFromState(TINT a_iState);
    virtual TBOOL CanUseFromState(TINT a_iState);
    virtual TBOOL CanSwapFromState(TINT a_iState);
    virtual TBOOL CanClimbFromState(TINT a_iState);
    virtual TBOOL IsFloatState(TINT a_iState);

    void ShowGloves(TBOOL a_bShow);
    // Puts them on her hands.
    void UpdateGloves();

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    TINT m_iRightHandNode;         // 0x4E0
    TINT m_iLeftHandNode;          // 0x4E4
    AModelInstance *m_pLeftGlove;  // 0x4E8
    AModelInstance *m_pRightGlove; // 0x4EC
    TBOOL m_bCanDoubleJump;        // 0x4F0: not after she threw a star in the air
    TFLOAT m_fAttackEndTime;       // 0x4F4: -1.0f when she isn't attacking
};

inline const ASandy::Data *ASandy::GetData() const { return (const Data *)GetTypeData(); }

#endif
