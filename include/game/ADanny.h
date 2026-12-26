#ifndef GAME_ADANNY_H
#define GAME_ADANNY_H

#include "game/APlayerEntity.h"

// Danny Phantom (0x4F0 bytes): hits, and shoots ecto bolts. Code in
// game/ADanny.cpp.
class ADanny : public APlayerEntity {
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
        STATE_Attack1 = 23,
        STATE_Attack1Hit = 24,
        STATE_Attack1End = 25,
        STATE_Attack2 = 26,
        STATE_Attack2Hit = 27,
        STATE_Attack2End = 28,
        STATE_Attack3 = 29,
        STATE_Attack3Hit = 30,
        STATE_AttackIdle = 31,
        STATE_Shoot = 32,
        STATE_ShootHit = 33, // the bolt leaves
        STATE_ShootEnd = 34,
        STATE_RunShoot = 35,
        STATE_RunShootHit = 36,
        STATE_RunShootEnd = 37,
        STATE_AirShoot = 38,
        STATE_AirShootHit = 39,
        STATE_AirShootEnd = 40,
        STATE_ClimbLeft = 41,
        STATE_ClimbRight = 42,
        STATE_ClimbUp = 43,
        STATE_ClimbDown = 44,
        STATE_ClimbIdle = 45,
        STATE_ClimbOff = 46,
        STATE_ClimbDownFrom = 47,
        STATE_ClimbLeap = 48,
        STATE_ClimbLeapFall = 49,
        STATE_Recoil1 = 50,
        STATE_Recoil2 = 51,
        STATE_Recoil3 = 52,
        STATE_KnockUp = 53,
        STATE_KnockLand = 54,
        STATE_KnockGetUp = 55,
        STATE_BlownUp = 56,
        STATE_BlownGetUp = 58,
        STATE_Die = 59,
        STATE_Dead = 60,
        STATE_Revive = 61,
        STATE_AllDead = 62,
        STATE_Restart = 63,
        STATE_Catapult = 64,
        STATE_CatapultFire = 65,
        STATE_Fidget1 = 66,
        STATE_Fidget2 = 67,
        STATE_Pound = 68,
        STATE_PoundFall = 69,
        STATE_PoundLand = 70,
        STATE_Use = 71,
        STATE_Float = 75,
        STATE_QuicksandIdle = 76,
        STATE_QuicksandWalk = 77,
        STATE_QuicksandJump = 78,
        STATE_ShellPickUp = 79,
        STATE_ShellReady = 80,
        STATE_ShellIdle = 81,
        STATE_ShellRun = 82,
        STATE_ShellThrow = 83,
        STATE_ShellDrop = 84,
        STATE_Unused1 = 85,
        STATE_Unused2 = 86,
        STATE_Celebrate = 87
    };

    // The data of its type (ABaseEntity::GetTypeData).
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "ADanny"; not read
        TFLOAT m_fTargetRange;     // 0x04
        TFLOAT m_fTargetMinDot;    // 0x08
        TFLOAT m_fTargetAngle;     // 0x0C
        TFLOAT m_fSpecialRange;    // 0x10
        TFLOAT m_fSpecialMinDot;   // 0x14
        TFLOAT m_fSpecialAngle;    // 0x18
        TFLOAT m_fLungeSpeed;      // 0x1C: of the first two attacks
        TFLOAT m_fLungeDrag;       // 0x20
        TINT m_iDamage;            // 0x24
        TINT m_iRecoil;            // 0x28
        TFLOAT m_fAttackAngle;     // 0x2C
        TFLOAT m_fAttackMinDot;    // 0x30
        TFLOAT m_fAttackHeight;    // 0x34
        TFLOAT m_fAttackRadius;    // 0x38
        TFLOAT m_fLunge3Speed;     // 0x3C: and of the third one
        TFLOAT m_fLunge3Drag;      // 0x40
        TINT m_iDamage3;           // 0x44
        TINT m_iRecoil3;           // 0x48
        TFLOAT m_fAttack3Angle;    // 0x4C
        TFLOAT m_fAttack3MinDot;   // 0x50
        TFLOAT m_fAttack3Height;   // 0x54
        TFLOAT m_fAttack3Radius;   // 0x58
        TFLOAT m_fBoltSpeed;       // 0x5C
        TFLOAT m_fBoltDeceleration; // 0x60
        TFLOAT m_fBoltGravity;     // 0x64
        TFLOAT m_fBoltLifetime;    // 0x68
        TINT m_iBoltDamage;        // 0x6C
        TFLOAT m_fSpecialCost;     // 0x70
        TINT m_iBoltRecoil;        // 0x74
        const TCHAR *m_szModel;    // 0x78
        const TCHAR *m_szIcon;     // 0x7C
        TBOOL m_bAIBlocks;            // 0x80
        TBOOL m_bAIFightsBack;            // 0x84
    };

    ADanny();
    virtual ~ADanny();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void OnDataLoad();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TINT GetCharacter() { return 1; }
    virtual TINT DoesAIFightBack();
    virtual TINT DoesAIBlock();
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
    virtual TBOOL CanSwapFromState(TINT a_iState);

    // Always TFALSE; TTRUE would stop it from moving and from being hit.
    TBOOL Unk7F111A34();

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    TINT m_iBoltNode; // 0x4E0
};

inline const ADanny::Data *ADanny::GetData() const { return (const Data *)GetTypeData(); }

#endif
