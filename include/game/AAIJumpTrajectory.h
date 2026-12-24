#ifndef GAME_AAIJUMPTRAJECTORY_H
#define GAME_AAIJUMPTRAJECTORY_H

#include "game/APathfindingComponent.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class ACollisionHitPool;

// The parabola of an AI character's jump (OpenToshi's), 0xC0 bytes:
// position(t) = m_vStart + m_vVelocity * t + m_vAcceleration * t * t,
// optionally with a second jump or a horizontal move that starts or stops
// part way. AAIMoveProbe checks jumps with it, and the ground motor follows
// one. Code in game/AAIJumpTrajectory.cpp.
class AAIJumpTrajectory {
public:
    // Trajectory::m_eJumpType
    enum JUMPTYPE {
        JUMPTYPE_None = -1,
        JUMPTYPE_Auto,         // CheckValidJump picks JumpAndMove or JumpThenMove
        JUMPTYPE_MoveThenStop, // the horizontal move stops at m_fHorizontalTime
        JUMPTYPE_JumpAndMove,  // the horizontal move lasts the whole jump
        JUMPTYPE_JumpThenMove  // the horizontal move starts at m_fHorizontalTime
    };

    // The jump that is followed (0x60 bytes)
    struct Trajectory {
        void Reset()
        {
            m_vAcceleration = TVector4::VEC_ZERO;
            m_vVelocity = TVector4::VEC_ZERO;
            m_vStart = TVector4::VEC_ZERO;
            m_fTotalTime = 0.0f;
            m_fSecondJumpSpeed = 0.0f;
            m_fSecondJumpTime = -1.0f;
            m_fHorizontalTime = -1.0f;
            m_vHorizontalVelocity = TVector4::VEC_ZERO;
            m_eJumpType = JUMPTYPE_Auto;
        }

        TVector4 m_vAcceleration;       // 0x00
        TVector4 m_vVelocity;           // 0x10
        TVector4 m_vStart;              // 0x20
        TFLOAT m_fTotalTime;            // 0x30
        TFLOAT m_fSecondJumpSpeed;      // 0x34
        TFLOAT m_fSecondJumpTime;       // 0x38: -1 for no second jump
        TFLOAT m_fHorizontalTime;       // 0x3C: -1 for none
        TVector4 m_vHorizontalVelocity; // 0x40
        TINT m_eJumpType;               // 0x50: JUMPTYPE
    };

    AAIJumpTrajectory();
    ~AAIJumpTrajectory();

    // Make and delete the pool of hit lists.
    static void Init();
    static void Destroy();

    TBOOL CheckSingleJump(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fGravity, TFLOAT a_fJumpSpeed,
                          TFLOAT a_fDistance, TFLOAT a_fSpeed, TUINT a_uiFlags,
                          APathfindingComponent::Obstruction *a_pObstruction, ACollisionHitPool *a_pHits);
    TBOOL CheckDoubleJump(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fGravity, TFLOAT a_fJumpSpeed,
                          TFLOAT a_fDistance, TFLOAT a_fSpeed, TUINT a_uiFlags,
                          APathfindingComponent::Obstruction *a_pObstruction, ACollisionHitPool *a_pHits);
    // Can a_pOwner jump from a_vStart to a_vGoal? What blocks it goes to
    // a_pObstruction.
    TBOOL CheckValidJump(ABaseEntity *a_pOwner, TVector4 a_vStart, TVector4 a_vGoal, TUINT a_uiFlags,
                         APathfindingComponent::Obstruction *a_pObstruction, TINT a_eJumpType, TBOOL a_bCheckGoal,
                         TBOOL a_bForce);

    TBOOL IsActive() const TSTRIPPED;
    void SetActive(TBOOL a_bActive) TSTRIPPED;
    TBOOL HasEnded() const TSTRIPPED;
    // Advances the jump; TFALSE once it's over.
    TBOOL Update(TFLOAT a_fDeltaTime);
    // The position a_fTime after the current time (at most the end).
    void GetPosition(TVector4 &a_rvPosition, TFLOAT a_fTime);
    void GetVelocity(TVector4 &a_rvVelocity);
    // Drops a_rvPosition onto standable ground; TFALSE if there's none.
    TBOOL IsValidPosition(TVector4 &a_rvPosition, TFLOAT a_fHeight);
    TBOOL CheckJumpCollision(TFLOAT a_fTime);
    TBOOL CheckFullJumpCollision(TUINT a_uiFlags, APathfindingComponent::Obstruction *a_pObstruction,
                                 ACollisionHitPool *a_pHits);
    // Gathers the collision objects around the whole jump.
    void CollectHits(ACollisionHitPool *a_pHits, ABaseEntity *a_pOwner, const TVector4 &a_rvStart, const TVector4 &a_rvGoal,
                     TUINT a_uiFlags, TFLOAT a_fHeight);
    // Does nothing (it is told if the jump is clear).
    void Unk7F14D1D8(TBOOL a_bClear);

    ABaseEntity *m_pOwner; // 0x00
    TVector4 m_vCreateAcceleration; // 0x10
    TVector4 m_vCreateVelocity;     // 0x20
    TVector4 m_vCreateStart;        // 0x30
    TFLOAT m_fCreateTotalTime;      // 0x40
    TFLOAT m_fTime;                 // 0x44
    TFLOAT m_fTimeScale;            // 0x48
    TBOOL m_bActive;                // 0x4C
    TBOOL m_bIgnoreClimbable;                 // 0x50
    Trajectory m_oTrajectory;       // 0x60
};

inline TBOOL AAIJumpTrajectory::IsActive() const { return m_bActive; }
inline TBOOL AAIJumpTrajectory::HasEnded() const { return m_fTime > m_oTrajectory.m_fTotalTime; }
inline void AAIJumpTrajectory::SetActive(TBOOL a_bActive) { m_bActive = a_bActive; }

#endif
