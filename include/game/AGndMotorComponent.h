#ifndef GAME_AGNDMOTORCOMPONENT_H
#define GAME_AGNDMOTORCOMPONENT_H

#include "game/AAIJumpTrajectory.h"
#include "game/ACollisionFunctor.h"
#include "game/AEntityComponent.h"
#include "game/AMoveHelper.h"
#include "game/AAIClimb.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class TObject;
class TTRB;
class ACollisionObject;
class TVector2;
struct AIMoveGoal_t;

// An AI character's ground motor (OpenToshi's AGndMotorComponent), 0x400
// bytes: its velocity and facing, the ground it stands on, and the walk, jump,
// fly and climb moves of the path finding. Code in game/AGndMotorComponent.cpp.
class AGndMotorComponent : public AEntityComponent, public T2DList<AGndMotorComponent>::Node {
public:
    // m_iMoveResult: what MoveToGoal returns; MOVERESULT_Moving also when it is there
    enum {
        MOVERESULT_Blocked,
        MOVERESULT_1,
        MOVERESULT_EntityInWay,
        MOVERESULT_Moving
    };

    // m_uiFlags
    enum {
        FLAG_CustomGravity = 0x1,    // m_fCustomGravity instead of the data's
        FLAG_CustomTraction = 0x2,   // m_vCustomTraction
        FLAG_CustomFriction = 0x4,   // m_vCustomFriction
        FLAG_ClampLength = 0x8,      // the speed's limit counts the height too
        FLAG_InsideTriangle = 0x10,  // on the ground, away from its triangle's edges
        FLAG_AtRest = 0x20,          // doesn't move
        FLAG_WantsTurn = 0x20,       // so it waits for a turn (AGndMotorManager)...
        FLAG_HasTurn = 0x40          // ...to look for what touches it
    };

    // m_iState
    enum {
        STATE_InAir,
        STATE_OnTerrain,
        STATE_OnEntity
    };

    // m_iMoveType
    enum {
        MOVETYPE_Walk,
        MOVETYPE_Jump,
        MOVETYPE_Fly,
        MOVETYPE_Climb // not in OpenToshi
    };

    // The ground's surface (OpenToshi's TCollisionSurface).
    struct Surface {
        TINT m_iSurface;         // 0x0
        TINT m_iType;          // 0x4
        const TCHAR *m_szName; // 0x8
    };

    // What all motors share
    // (data/entities/GlobalData/AMovementComponentData.trb).
    struct Data {
        const TCHAR *m_szName; // 0x0: "AMovementComponent"; not read
        TFLOAT m_fGravity;            // 0x4
        TVector4 *m_pvGroundTraction; // 0x8
        TVector4 *m_pvAirTraction;    // 0xC
        TVector4 *m_pvGroundFriction; // 0x10
        TVector4 *m_pvAirFriction;    // 0x14
    };

    // The ground that FindGroundContact found (0x30 bytes).
    struct GroundContactInfo {
        enum {
            FLAG_HasTriangle = 1, // it is a mesh
            FLAG_InsideEdges = 2  // the entity isn't near the triangle's edges
        };

        GroundContactInfo() : m_uiFlags(0) {}

        TFLOAT m_fDistance;                              // 0x0
        TVector4 m_vNormal; // 0x10
        ACollisionObject *m_pObject;                         // 0x20
        TINT m_iSurface;                                 // 0x24
        TUINT m_uiFlags;                                 // 0x28
    };

    AGndMotorComponent(ABaseEntity *a_pOwner);
    virtual ~AGndMotorComponent();
    virtual void Tick(TFLOAT a_fDeltaTime); // OpenToshi's Tick
    virtual void ResetComponent();                    // OpenToshi's ResetComponent

    // Load and free sm_pData.
    static void InitialiseData();
    static void DeinitialiseData();
    // Can a character stand on the object?
    static TBOOL IsStandableCollisionObject(ACollisionObject *a_pObject, const TVector4 &a_rcNormal);
    // The point of the segment closest to a_rcPoint; TFALSE if it is off the
    // segment.
    static TBOOL GetClosestPointOnSegment2D(const TVector2 &a_rcStart, const TVector2 &a_rcEnd, const TVector2 &a_rcPoint,
                                            TVector2 &a_rvOut);

    void StopImmediate();
    // Moves towards the goal: 0 can't, 3 arrived or on its way, 2 an entity is
    // in the way.
    TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType);
    // Is it on the ground, or nearer to it than a_fDistance?
    TBOOL IsOnGround(TFLOAT a_fDistance);
    void SetAcceleration(const TVector4 &a_rcValue);
    void SetVelocity(const TVector4 &a_rcVelocity);
    TFLOAT GetGravity();
    // Throws it: it can't steer for a_fTime, and slows down by a_fDrag.
    void Launch(const TVector4 &a_rcVelocity, TFLOAT a_fTime, TFLOAT a_fDrag, TBOOL a_bFace);
    // Puts the entity at a_rcPosition, facing the way it moved.
    void MoveTo(const TVector4 &a_rcPosition);

    const TVector4 &GetVelocity() const TSTRIPPED;
    void SetFacing(const TVector4 &a_rcFacing) TSTRIPPED;
    TFLOAT GetCurrentSpeed() const TSTRIPPED;
    const TVector4 &GetDesiredFacing() const TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    void SetCustomGravity(TFLOAT a_fGravity) TSTRIPPED;
    void SetCustomTraction(const TVector4 &a_rcTraction) TSTRIPPED;
    void SetCustomFriction(const TVector4 &a_rcFriction) TSTRIPPED;

    static Data *sm_pData;
    static TTRB *sm_pTRB;

private:
    ABaseEntity *GetEntity() const TSTRIPPED;
    TINT WalkToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);
    TINT ClimbToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);
    TINT JumpToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);
    TINT FlyToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);
    TBOOL FindGroundContact(TFLOAT a_fTolerance, GroundContactInfo *a_pContact);
    const TVector4 &GetTraction();
    const TVector4 &GetFriction();
    void UpdateTouches(TFLOAT a_fDeltaTime);
    void UpdateGroundContact(TFLOAT a_fDeltaTime);
    void UpdateCharacterMovement(TFLOAT a_fDeltaTime);
    void UpdateAIWalk(TFLOAT a_fDeltaTime);
    void UpdateAIJump(TFLOAT a_fDeltaTime);
    void UpdateAIFly(TFLOAT a_fDeltaTime);
    void UpdateAIClimb(TFLOAT a_fDeltaTime);
    // Pushes the entity out of an entity it overlaps, the shortest way.
    void ResolveAABBCollisions();
    // Tries the a_riAttempt-th way out of what it is stuck in; -1 once free.
    void TryUnStick(TINT &a_riAttempt);

public:
    TVector4 m_vAcceleration; // 0x20
    TVector4 m_vVelocity;             // 0x30
    TFLOAT m_fSpeed;                  // 0x40: the most it goes
    TFLOAT m_fTerminalVelocity;       // 0x44: the most it falls
    TINT m_iState;                    // 0x48
    TFLOAT m_fGroundDistance;         // 0x4C
    TVector4 m_vGroundNormal; // 0x50
    TObject *m_pGroundObject;         // 0x60: what it stands on
    TVector4 m_vLastPosition; // 0x70
    TBOOL m_bHasReactionForce;        // 0x80: something pushes it
    AMoveHelperTouchList m_oTouched; // 0x90
    TFLOAT m_fCurrentSpeed;           // 0x280
    TVector4 m_vFacing; // 0x290
    TVector4 m_vDesiredFacing;        // 0x2A0
    TFLOAT m_fLaunchTime;             // 0x2B0
    TFLOAT m_fLaunchDrag;             // 0x2B4
    TINT m_iMoveType;                 // 0x2B8
    AAIJumpTrajectory m_oJump; // 0x2C0
    AAIClimb m_oClimb; // 0x380
    TFLOAT m_fMoveDeltaTime;          // 0x3C0: of the last MoveToGoal
    TINT m_iStuckCount;               // 0x3C4: -1 when it isn't stuck
    TFLOAT m_fCustomGravity;          // 0x3C8
    TVector4 m_vCustomFriction; // 0x3D0
    TVector4 m_vCustomTraction;       // 0x3E0
    TFLOAT m_fLastGroundVelocityY;    // 0x3F0
    TUINT m_uiFlags;                  // 0x3F4
    const Surface *m_pSurface;        // 0x3F8
    TINT m_iMoveResult;               // 0x3FC: what MoveToGoal returns
};

inline ABaseEntity *AGndMotorComponent::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

inline const TVector4 &AGndMotorComponent::GetVelocity() const { return m_vVelocity; }
inline void AGndMotorComponent::SetCustomGravity(TFLOAT a_fGravity)
{
    m_fCustomGravity = a_fGravity;
    m_uiFlags |= 1;
}

inline void AGndMotorComponent::SetCustomTraction(const TVector4 &a_rcTraction)
{
    m_vCustomTraction = a_rcTraction;
    m_uiFlags |= 2;
}

inline void AGndMotorComponent::SetCustomFriction(const TVector4 &a_rcFriction)
{
    m_vCustomFriction = a_rcFriction;
    m_uiFlags |= 4;
}

inline void AGndMotorComponent::SetFacing(const TVector4 &a_rcFacing) { m_vFacing = a_rcFacing; }
inline TFLOAT AGndMotorComponent::GetCurrentSpeed() const { return m_fCurrentSpeed; }
inline const TVector4 &AGndMotorComponent::GetDesiredFacing() const { return m_vDesiredFacing; }
inline TBOOL AGndMotorComponent::IsFlagged(TUINT a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }

// The surface with a collision group's number, and the one of everything else
// (OpenToshi's CollisionSurfaces, game/ACollisionSurfaces.cpp).
const AGndMotorComponent::Surface *GetSurface(TINT a_iSurface) ;
const AGndMotorComponent::Surface *GetDefaultSurface();

#endif
