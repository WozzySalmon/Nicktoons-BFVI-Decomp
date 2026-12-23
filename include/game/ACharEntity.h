#ifndef GAME_ACHARENTITY_H
#define GAME_ACHARENTITY_H

#include "game/AVisibleEntity.h"

class AAIBehaviour;
class AAIHint;
class AAISchedule;
class TUnk7F0BE9A4;

// A character driven by the AI (OpenToshi's; 0x170 bytes): it has a motor, a
// path finding, a behaviour and a schedule, and runs the states of its current
// AI task. Code in game/Unk7F0C2A84.cpp.
class ACharEntity : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    // m_iTurnFlags
    enum {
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
            TFLOAT m_fUnk08;
            TFLOAT m_fUnk0C;
        };

        TFLOAT m_fUnk00;
        TFLOAT m_fForce1; // 0x4: recoil 1, without a lift
        TFLOAT m_fUnk08;
        TFLOAT m_fUnk0C;
        Recoil m_aRecoils[4]; // 0x10: recoils 2 to 5
    };

    ACharEntity() __asm__("fn_7F0C2AA8");
    virtual ~ACharEntity();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0C30D4");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("fn_7F0C4788");
    virtual void Create() __asm__("fn_7F0C2C60");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0C4280");
    virtual APathfindingComponent *GetPathfinding() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F0C3324");
    // The push on something that touches it (OpenToshi's GetReactionForce).
    virtual TVector4 GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity) __asm__("fn_7F0C457C");
    virtual TUnk7F082750 *GetCollisionObject() __asm__("Unk7F0C4A08__11ACharEntity");
    // How high it can step up.
    virtual TFLOAT GetStepUpHeight() __asm__("Unk7F0C4A10__11ACharEntity");

    virtual AAISchedule *GetSchedule() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual AAIBehaviour *GetBehaviour() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk7F0BE9A4 *GetMotor() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT GetVisualRange() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT GetWalkSpeed() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT GetRunSpeed() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual TFLOAT GetFleeRange() __asm__("Unk7F0C4A40__11ACharEntity");
    // Runs the states of an AI task (AAISchedule::StartTask).
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void HandleTaskFailed(TINT a_eTask);
    virtual void HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone);
    virtual TINT GetMaxLife() __asm__("Unk7F0C4A54__11ACharEntity");
    virtual TBOOL IsDead() __asm__("Unk7F0C4A5C__11ACharEntity");
    // Is thrown back by a hit of this kind.
    virtual void ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection) __asm__("fn_7F0C431C");
    virtual void OnRecoil(TINT a_iRecoil) __asm__("Unk7F0C4A74__11ACharEntity");
    virtual void CreateBehaviour() = 0;
    virtual void CreateSchedule() = 0;
    virtual void InitialiseComponents() __asm__("fn_7F0C2F78");
    // Hits what is in front of it with a_iMessage: within a_fRadius of the
    // point a_fForward ahead, and in front of its facing turned by a_fAngle.
    // Returns how many things it hit.
    virtual TINT CheckMeleeCollision(TFLOAT a_fAngle, TINT a_iMessage, TINT a_iAttackType, TFLOAT a_fMinDot, TFLOAT a_fRadius,
                                     TFLOAT a_fHeight, TFLOAT a_fForward, TINT a_iDamage, TINT a_iRecoil) __asm__("fn_7F0C3440");
    // Whether its melee attacks hit this one.
    virtual TBOOL CanHit(ABaseEntity *a_pEntity) __asm__("Unk7F0C4A78__11ACharEntity");
    virtual void UpdateComponents(TFLOAT a_fDeltaTime) __asm__("fn_7F0C3174");
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime) __asm__("fn_7F0C3C5C");
    virtual void UpdateFacing(TFLOAT a_fDeltaTime) __asm__("fn_7F0C3EA4");
    virtual TVector4 GetDesiredFacing() __asm__("fn_7F0C3F20");
    virtual const TurnSettings *GetTurnSettings() __asm__("fn_7F0C3F50");
    virtual TBOOL UpdateKnock(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4A80__11ACharEntity");
    virtual TFLOAT GetRecoilFactor() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage) __asm__("Unk7F0C4A94__11ACharEntity");
    // The states of the tasks: Init starts one, Update returns TTRUE at its
    // end.
    virtual void InitIdleState() __asm__("Unk7F0C4A98__11ACharEntity");
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4A9C__11ACharEntity");
    virtual void InitFidgetState() __asm__("Unk7F0C4AA4__11ACharEntity");
    virtual TBOOL UpdateFidgetState(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4AA8__11ACharEntity");
    virtual void InitMoveState() __asm__("Unk7F0C4AB0__11ACharEntity");
    virtual TBOOL UpdateMoveState(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4AB4__11ACharEntity");
    virtual void InitAttackState() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void InitRecoilState() __asm__("fn_7F0C3380");
    virtual TBOOL UpdateRecoilState(TFLOAT a_fDeltaTime) __asm__("fn_7F0C33BC");
    virtual void InitBlockState() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void InitDeathState() __asm__("Unk7F0C4AD4__11ACharEntity");
    virtual TBOOL UpdateDeathState(TFLOAT a_fDeltaTime) __asm__("Unk7F0C4AD8__11ACharEntity");

    // Load and free ms_pEntityData.
    static void InitialiseStatic() __asm__("fn_7F0C2D94");
    static void DeinitialiseStatic() __asm__("fn_7F0C2E50");

    void AddComponents() __asm__("fn_7F0C2E94");
    // Being hit: the kind and the direction (made level and normalised).
    void SetRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection) __asm__("fn_7F0C33F0");
    void UpdateStatesForTask(TFLOAT a_fDeltaTime) __asm__("fn_7F0C3C00");
    void StartInvalidTask() __asm__("fn_7F0C3D70");
    // Turns it towards a_rcTarget as a_rcSettings allow.
    void TurnToFace(TFLOAT a_fDeltaTime, const TVector4 &a_rcTarget, const TurnSettings &a_rcSettings) __asm__("fn_7F0C3FE0");
    TVector4 GetEyePosition() __asm__("fn_7F0C4204");
    TBOOL CanOccupyPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0C4644");
    // Whether the state's sounds or animations have ended.
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    // The path finding's flags.
    void SetCanWalk(TBOOL a_bCanWalk) __asm__("fn_7F0C4854");
    void SetCanJump(TBOOL a_bCanJump) __asm__("fn_7F0C4880");
    void SetCanDoubleJump(TBOOL a_bCanDoubleJump) __asm__("fn_7F0C48AC");
    void SetFlag10(TBOOL a_bUnk) __asm__("fn_7F0C48D8");
    void SetUseNetwork(TBOOL a_bUseNetwork) __asm__("fn_7F0C4904");

    // Whether the states of this AI task have ended.
    TBOOL HasFinishedTask(TINT a_eTask) const TSTRIPPED;

    static EntityData *ms_pEntityData __asm__("lbl_80135520");
    static TTRB *ms_pTRB __asm__("lbl_80135524");

    TBOOL m_iUnk120;                    // 0x120: a player moves it, not the AI
    TINT m_iHealth;                     // 0x124
    TFLOAT m_fTurnSpeed;                // 0x128
    TINT m_iTurnFlags;                  // 0x12C
    TUINT8 m_aUnk130[0x4];
    TINT m_iRecoil;                     // 0x134: -1 for none
    TVector4 m_vRecoilDirection; // 0x140
    TINT m_eCurrentTask;                // 0x150: -1 for none
    TUnk7F0BE9A4 *m_pMotor;             // 0x154
    TUnk7F082750 *m_pCollision;         // 0x158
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
inline TUnk7F082750 *ACharEntity::GetCollisionObject() { return m_pCollision; }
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
