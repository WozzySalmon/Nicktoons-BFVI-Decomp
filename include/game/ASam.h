#ifndef GAME_ASAM_H
#define GAME_ASAM_H

#include "game/APlayerEntity.h"

class AEntityParams;
class ASamPeelerSuit;

// Sam Manson (0x500 bytes): hits, and throws peelers. Code in
// game/ASam.cpp.
class ASam : public APlayerEntity {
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
        STATE_Shoot = 32,
        STATE_ShootHit = 33,
        STATE_ShootEnd = 34,
        STATE_RunShoot = 35,
        STATE_RunShootHit = 36,
        STATE_RunShootEnd = 37,
        STATE_AirShoot = 38,
        STATE_AirShootHit = 39,
        STATE_AirShootEnd = 40,
        STATE_Recoil1 = 41,
        STATE_Recoil2 = 42,
        STATE_Recoil3 = 43,
        STATE_KnockUp = 44,
        STATE_KnockLand = 45,
        STATE_KnockGetUp = 46,
        STATE_BlownUp = 47,
        STATE_BlownGetUp = 49,
        STATE_Die = 50,
        STATE_Dead = 51,
        STATE_Revive = 52,
        STATE_AllDead = 53,
        STATE_Restart = 54,
        STATE_Catapult = 55,
        STATE_CatapultFire = 56,
        STATE_Pound = 57,
        STATE_PoundFall = 58,
        STATE_PoundLand = 59,
        STATE_ClimbLeft = 60,
        STATE_ClimbRight = 61,
        STATE_ClimbUp = 62,
        STATE_ClimbDown = 63,
        STATE_ClimbIdle = 64,
        STATE_ClimbOff = 65,
        STATE_ClimbDownFrom = 66,
        STATE_ClimbLeap = 67,
        STATE_ClimbLeapFall = 68,
        STATE_Float = 69,
        STATE_QuicksandIdle = 70,
        STATE_QuicksandWalk = 71,
        STATE_QuicksandJump = 72,
        STATE_ShellPickUp = 73,
        STATE_ShellReady = 74,
        STATE_ShellIdle = 75,
        STATE_ShellRun = 76,
        STATE_ShellThrow = 77,
        STATE_ShellDrop = 78,
        STATE_Use = 79,
        STATE_Unused1 = 80,
        STATE_Unused2 = 81,
        STATE_Block = 82,
        STATE_Celebrate = 83,
        STATE_Fidget1 = 84,
        STATE_Fidget2 = 85
    };

    // The data of her type (ABaseEntity::GetTypeData).
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "ASam"; not read
        const TCHAR *m_szModel;       // 0x04
        const TCHAR *m_szIcon;        // 0x08
        TFLOAT m_fVisualRange;        // 0x0C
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
        TFLOAT m_fPeelerSpeed;        // 0x68
        TFLOAT m_fPeelerDeceleration; // 0x6C
        TFLOAT m_fPeelerGravity;      // 0x70
        TFLOAT m_fPeelerLifetime;     // 0x74
        TINT m_iPeelerDamage;         // 0x78
        TFLOAT m_fSpecialCost;        // 0x7C
        TINT m_iPeelerRecoil;         // 0x80
        TBOOL m_bAIBlocks;               // 0x84
        TBOOL m_bAIFightsBack;               // 0x88
    };

    ASam();
    virtual ~ASam();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pParams);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual TINT GetCharacter() { return 4; }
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
    virtual TBOOL CanSwapFromState(TINT a_iState);

    // Puts her into her peeler suit, or out of it.
    void SetInSuit(TBOOL a_bInSuit);

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    TINT m_iHandNode;         // 0x4E0
    TBOOL m_bCanDoubleJump;   // 0x4E4: not after she threw a peeler in the air
    TINT m_iSuitID;           // 0x4E8: the entity that is her in the suit, or -1
    TBOOL m_bInSuit;          // 0x4EC
    ASamPeelerSuit *m_pSuit;  // 0x4F0
};

inline const ASam::Data *ASam::GetData() const { return (const Data *)GetTypeData(); }

#endif
