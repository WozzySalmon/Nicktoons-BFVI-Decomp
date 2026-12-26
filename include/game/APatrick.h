#ifndef GAME_APATRICK_H
#define GAME_APATRICK_H

#include "game/APlayerEntity.h"

// Patrick Star (0x510 bytes): hits, and slides on his belly into things. Code
// in game/APatrick.cpp.
class APatrick : public APlayerEntity {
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
        STATE_Slide = 32,
        STATE_SlideEnd = 33,
        STATE_Attack1 = 34,
        STATE_Attack1Hit = 35,
        STATE_Attack1End = 36,
        STATE_Attack2 = 37,
        STATE_Attack2Hit = 38,
        STATE_Attack2End = 39,
        STATE_Attack3 = 40,
        STATE_Attack3Hit = 41,
        STATE_AttackIdle = 42,
        STATE_Die = 45,
        STATE_Dead = 46,
        STATE_Revive = 47,
        STATE_AllDead = 48,
        STATE_Restart = 49,
        STATE_Catapult = 50,
        STATE_CatapultFire = 51,
        STATE_Pound = 52,
        STATE_PoundFall = 53,
        STATE_PoundLand = 54,
        STATE_ClimbLeft = 55,
        STATE_ClimbRight = 56,
        STATE_ClimbUp = 57,
        STATE_ClimbDown = 58,
        STATE_ClimbIdle = 59,
        STATE_ClimbOff = 60,
        STATE_ClimbDownFrom = 61,
        STATE_ClimbLeap = 62,
        STATE_ClimbLeapFall = 63,
        STATE_Float = 68,
        STATE_QuicksandIdle = 69,
        STATE_QuicksandWalk = 70,
        STATE_QuicksandJump = 71,
        STATE_ShellPickUp = 72,
        STATE_ShellReady = 73,
        STATE_ShellIdle = 74,
        STATE_ShellRun = 75,
        STATE_ShellThrow = 76,
        STATE_ShellDrop = 77,
        STATE_Fidget1 = 78,
        STATE_Fidget2 = 79,
        STATE_Use = 80,
        STATE_Unused1 = 81,
        STATE_Unused2 = 82,
        STATE_Celebrate = 83
    };

    // The data of his type (ABaseEntity::GetTypeData).
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "APatrick"; not read
        TFLOAT m_fVisualRange;     // 0x04
        TFLOAT m_afUnused08[13];   // 0x08: 0.5, 0, 5, 0, 1.5, 1, -1, 1, 5, 0, 1, 0.75, 0.3
        TFLOAT m_fSlideSpeed;      // 0x3C
        TFLOAT m_fSlideAcceleration; // 0x40: by the stick, or towards his target
        TFLOAT m_fSlideStartSpeed; // 0x44
        TINT m_iSlideDamage;       // 0x48
        TINT m_iSlideRecoil;       // 0x4C
        TFLOAT m_fSpecialCost;     // 0x50
        TFLOAT m_fMaxTilt;         // 0x54: how far he leans into a turn
        TFLOAT m_fTiltSpeed;       // 0x58
        TFLOAT m_fCrashShake;      // 0x5C: of the camera when he slides into a wall
        TFLOAT m_fCrashShakeTime;  // 0x60
        TFLOAT m_fCrashSpeed;      // 0x64: how he bounces off it
        TFLOAT m_fCrashDrag;       // 0x68
        TFLOAT m_fLungeSpeed;      // 0x6C: of the first two attacks
        TFLOAT m_fLungeDrag;       // 0x70
        TINT m_iDamage;            // 0x74
        TINT m_iRecoil;            // 0x78
        TFLOAT m_fAttackAngle;     // 0x7C
        TFLOAT m_fAttackMinDot;    // 0x80
        TFLOAT m_fAttackRadius;    // 0x84
        TFLOAT m_fAttackHeight;    // 0x88
        TFLOAT m_fLunge3Speed;     // 0x8C: and of the third one
        TFLOAT m_fLunge3Drag;      // 0x90
        TINT m_iDamage3;           // 0x94
        TINT m_iRecoil3;           // 0x98
        TFLOAT m_fAttack3Angle;    // 0x9C: only for the check for a blown up enemy
        TFLOAT m_fAttack3MinDot;   // 0xA0
        TFLOAT m_fAttack3Height;   // 0xA4
        TFLOAT m_fAttack3Radius;   // 0xA8
        const TCHAR *m_szModel;    // 0xAC
        const TCHAR *m_szIcon;     // 0xB0
        const TCHAR *m_szUnusedModel; // 0xB4: "Patrick.trb" again
        TINT m_iUnusedB8;          // 0xB8: 5
        TFLOAT m_fTargetRange;     // 0xBC
        TFLOAT m_fTargetMinDot;    // 0xC0
        TFLOAT m_fTargetAngle;     // 0xC4
        TFLOAT m_fSpecialRange;    // 0xC8
        TFLOAT m_fSpecialMinDot;   // 0xCC
        TFLOAT m_fSpecialAngle;    // 0xD0
        TBOOL m_bAIBlocks;            // 0xD4
        TBOOL m_bAIFightsBack;            // 0xD8
    };

    APatrick();
    virtual ~APatrick();

    virtual void Create();
    virtual void PreRenderUpdate();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TINT GetCharacter() { return 2; }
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
    virtual TBOOL CanMove();
    virtual TBOOL CanJumpFromState(TINT a_iState);
    virtual TBOOL CanAttackFromState(TINT a_iState);
    virtual TBOOL CanChainFromState(TINT a_iState);
    virtual TBOOL CanSwapFromState(TINT a_iState);

    // The special attack: he slides until its time is over, he jumps or he
    // hits a wall.
    void UpdateSlide(TFLOAT a_fDeltaTime);

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    TFLOAT m_fUnused4E0;           // 0x4E0
    TVector4 m_vSlideDirection; // 0x4F0
    TFLOAT m_fTilt;             // 0x500
};

inline const APatrick::Data *APatrick::GetData() const { return (const Data *)GetTypeData(); }

#endif
