#ifndef GAME_ACHARENTITY_H
#define GAME_ACHARENTITY_H

#include "game/AVisibleEntity.h"

class AAIBehaviour;
class AAIHint;
class AAISchedule;
class AGndMotorComponent;

// A character driven by the AI (OpenToshi's; 0x170 bytes): it has a motor, a
// path finding, a behaviour and a schedule, and runs the states of its current
// AI task. Code in game/ACharEntity.cpp.
class ACharEntity : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    // m_iRecoil: how something reacts to a hit. The first three get stronger
    enum {
        RECOIL_Unset = -1,
        RECOIL_None,
        RECOIL_1,
        RECOIL_2,
        RECOIL_3,
        RECOIL_KnockUp,
        RECOIL_BlownUp
    };

    // m_iTurnFlags
    enum {
        TURNFLAG_None = 0,
        TURNFLAG_Left = 1,
        TURNFLAG_Right = 2
    };

    enum {
        TASK_Invalid = -1
    };

    // How TurnToFace turns.
    struct TurnSettings {
        TFLOAT m_fMinAngle;     // 0x0: below it the character doesn't turn
        TFLOAT m_fMaxTurnSpeed; // 0x4
        TFLOAT m_fMinTurnSpeed; // 0x8
        TFLOAT m_fAcceleration; // 0xC
        TFLOAT m_fDeceleration; // 0x10
    };

    // What all characters share: how they are thrown back by a hit
    // (data/entities/GlobalData/ACharEntityData.trb).
    struct EntityData {
        struct Recoil {
            TFLOAT m_fForce;  // 0x0
            TFLOAT m_fLift;   // 0x4
            TFLOAT m_fTime;
            TFLOAT m_fDrag;
        };

        const TCHAR *m_szName; // 0x0: "ACharEntity"; not read
        TFLOAT m_fForce1; // 0x4: recoil 1, without a lift
        TFLOAT m_fTime1;
        TFLOAT m_fDrag1;
        Recoil m_aRecoils[4]; // 0x10: recoils 2 to 5
    };

    ACharEntity();
    virtual ~ACharEntity();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void Create();
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual APathfindingComponent *GetPathfinding();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    // The push on something that touches it (OpenToshi's GetReactionForce).
    virtual TVector4 GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity);
    virtual ACollisionObject *GetCollisionObject();
    // How high it can step up.
    virtual TFLOAT GetStepUpHeight();

    virtual AAISchedule *GetSchedule();
    virtual AAIBehaviour *GetBehaviour();
    virtual AGndMotorComponent *GetMotor();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TFLOAT GetFleeRange();
    // Runs the states of an AI task (AAISchedule::StartTask).
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void HandleTaskFailed(TINT a_eTask);
    virtual void HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone);
    virtual TINT GetMaxLife();
    virtual TBOOL IsDead();
    // Is thrown back by a hit of this kind.
    virtual void ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection);
    virtual void OnRecoil(TINT a_iRecoil);
    virtual void CreateBehaviour() = 0;
    virtual void CreateSchedule() = 0;
    virtual void InitialiseComponents();
    // Hits what is in front of it with a_iMessage: within a_fRadius of the
    // point a_fForward ahead, and in front of its facing turned by a_fAngle.
    // Returns how many things it hit.
    virtual TINT CheckMeleeCollision(TFLOAT a_fAngle, TINT a_iMessage, TINT a_iAttackType, TFLOAT a_fMinDot, TFLOAT a_fRadius,
                                     TFLOAT a_fHeight, TFLOAT a_fForward, TINT a_iDamage, TINT a_iRecoil);
    // Whether its melee attacks hit this one.
    virtual TBOOL CanHit(ABaseEntity *a_pEntity);
    virtual void UpdateComponents(TFLOAT a_fDeltaTime);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual void UpdateFacing(TFLOAT a_fDeltaTime);
    virtual TVector4 GetDesiredFacing();
    virtual const TurnSettings *GetTurnSettings();
    virtual TBOOL UpdateKnock(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetRecoilFactor();
    virtual void AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage);
    // The states of the tasks: Init starts one, Update returns TTRUE at its
    // end.
    virtual void InitIdleState();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitFidgetState();
    virtual TBOOL UpdateFidgetState(TFLOAT a_fDeltaTime);
    virtual void InitMoveState();
    virtual TBOOL UpdateMoveState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual void InitRecoilState();
    virtual TBOOL UpdateRecoilState(TFLOAT a_fDeltaTime);
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual void InitDeathState();
    virtual TBOOL UpdateDeathState(TFLOAT a_fDeltaTime);

    // Load and free ms_pEntityData.
    static void InitialiseStatic();
    static void DeinitialiseStatic();

    void AddComponents();
    // Being hit: the kind and the direction (made level and normalised).
    void SetRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection);
    void UpdateStatesForTask(TFLOAT a_fDeltaTime);
    void StartInvalidTask();
    // Turns it towards a_rcTarget as a_rcSettings allow.
    void TurnToFace(TFLOAT a_fDeltaTime, const TVector4 &a_rcTarget, const TurnSettings &a_rcSettings);
    TVector4 GetEyePosition();
    TBOOL CanOccupyPosition(const TVector4 &a_rcPosition);
    // Whether the state's sounds or animations have ended.
    TBOOL HasStateFinished();
    // The path finding's flags.
    void SetCanWalk(TBOOL a_bCanWalk);
    void SetCanJump(TBOOL a_bCanJump);
    void SetCanDoubleJump(TBOOL a_bCanDoubleJump);
    void SetClimbing(TBOOL a_bOn);
    void SetUseNetwork(TBOOL a_bUseNetwork);

    // Whether the states of this AI task have ended.
    TBOOL HasFinishedTask(TINT a_eTask) const TSTRIPPED;

    static EntityData *ms_pEntityData;
    static TTRB *ms_pTRB;

    TBOOL m_bHuman;                    // 0x120: a player moves it, not the AI
    TINT m_iHealth;                     // 0x124
    TFLOAT m_fTurnSpeed;                // 0x128
    TINT m_iTurnFlags;                  // 0x12C
    TUINT8 m_aUnk130[0x4];
    TINT m_iRecoil;                     // 0x134: -1 for none
    TVector4 m_vRecoilDirection; // 0x140
    TINT m_eCurrentTask;                // 0x150: -1 for none
    AGndMotorComponent *m_pMotor;             // 0x154
    ACollisionObject *m_pCollision;         // 0x158
    AAIBehaviour *m_pBehaviour;         // 0x15C
    AAISchedule *m_pSchedule;           // 0x160
    APathfindingComponent *m_pPathfinding; // 0x164
    TBOOL m_bAttackFailed;              // 0x168
    AAIHint *m_pHint;                   // 0x16C: the hint it touches
};

inline TBOOL ACharEntity::HasFinishedTask(TINT a_eTask) const { return m_eCurrentTask != a_eTask; }

// The inline virtual functions, in the original's order.
inline AAISchedule *ACharEntity::GetSchedule() { return m_pSchedule; }
inline AAIBehaviour *ACharEntity::GetBehaviour() { return m_pBehaviour; }
inline APathfindingComponent *ACharEntity::GetPathfinding() { return m_pPathfinding; }
inline ACollisionObject *ACharEntity::GetCollisionObject() { return m_pCollision; }
inline TFLOAT ACharEntity::GetStepUpHeight() { return 0.2f; }
inline TFLOAT ACharEntity::GetVisualRange() { return 5.0f; }
inline TFLOAT ACharEntity::GetWalkSpeed() { return 1.5f; }
inline TFLOAT ACharEntity::GetRunSpeed() { return 4.0f; }
inline TFLOAT ACharEntity::GetFleeRange() { return 5.0f; }
inline TINT ACharEntity::Unk7F0C4A4C() { return 1; }
inline TINT ACharEntity::GetMaxLife() { return 5; }
inline TBOOL ACharEntity::IsDead() { return m_iHealth <= 0; }
inline void ACharEntity::OnRecoil(TINT a_iRecoil) {}
inline TBOOL ACharEntity::CanHit(ABaseEntity *a_pEntity) { return TFALSE; }
inline TBOOL ACharEntity::UpdateKnock(TFLOAT a_fDeltaTime) { return TFALSE; }
inline TFLOAT ACharEntity::GetRecoilFactor() { return 1.0f; }
inline void ACharEntity::AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage) {}
inline void ACharEntity::InitIdleState() {}
inline TBOOL ACharEntity::UpdateIdleState(TFLOAT a_fDeltaTime) { return TFALSE; }
inline void ACharEntity::InitFidgetState() {}
inline TBOOL ACharEntity::UpdateFidgetState(TFLOAT a_fDeltaTime) { return TFALSE; }
inline void ACharEntity::InitMoveState() {}
inline TBOOL ACharEntity::UpdateMoveState(TFLOAT a_fDeltaTime) { return TFALSE; }
inline void ACharEntity::InitAttackState() {}
inline TBOOL ACharEntity::UpdateAttackState(TFLOAT a_fDeltaTime) { return TTRUE; }
inline void ACharEntity::InitBlockState() {}
inline TBOOL ACharEntity::UpdateBlockState(TFLOAT a_fDeltaTime) { return TTRUE; }
inline void ACharEntity::InitDeathState() {}
inline TBOOL ACharEntity::UpdateDeathState(TFLOAT a_fDeltaTime) { return TTRUE; }

#endif
