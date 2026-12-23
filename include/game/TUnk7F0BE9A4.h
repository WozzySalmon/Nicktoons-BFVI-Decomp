#ifndef GAME_TUNK7F0BE9A4_H
#define GAME_TUNK7F0BE9A4_H

#include "game/AAIJumpTrajectory.h"
#include "game/ACollisionFunctor.h"
#include "game/AEntityComponent.h"
#include "game/TUnk7F0C9FFC.h"
#include "game/TUnk7F14ADCC.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class TObject;
class TTRB;
class TUnk7F082750;
class TVector2;
struct AIMoveGoal_t;

// An AI character's ground motor (OpenToshi's AGndMotorComponent), 0x400
// bytes: its velocity and facing, the ground it stands on, and the walk, jump,
// fly and climb moves of the path finding. Code in game/Unk7F0BE9A4.cpp.
class TUnk7F0BE9A4 : public AEntityComponent, public T2DList<TUnk7F0BE9A4>::Node {
public:
    // m_uiFlags
    enum {
        FLAG_CustomGravity = 0x1,    // m_fCustomGravity instead of the data's
        FLAG_CustomTraction = 0x2,   // m_vCustomTraction
        FLAG_CustomFriction = 0x4,   // m_vCustomFriction
        FLAG_ClampLength = 0x8,      // the speed's limit counts the height too
        FLAG_InsideTriangle = 0x10,  // on the ground, away from its triangle's edges
        FLAG_AtRest = 0x20,          // doesn't move
        FLAG_WantsTurn = 0x20,       // so it waits for a turn (TUnk80135548)...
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
        TINT m_iUnk00;         // 0x0
        TINT m_iType;          // 0x4
        const TCHAR *m_szName; // 0x8
    };

    // What all motors share
    // (data/entities/GlobalData/AMovementComponentData.trb).
    struct Data {
        TFLOAT m_fUnk00;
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
        TUnk7F082750 *m_pObject;                         // 0x20
        TINT m_iSurface;                                 // 0x24
        TUINT m_uiFlags;                                 // 0x28
    };

    TUnk7F0BE9A4(ABaseEntity *a_pOwner) __asm__("fn_7F0BE9A4");
    virtual ~TUnk7F0BE9A4();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0C00E4"); // OpenToshi's Tick
    virtual void ResetComponent() __asm__("fn_7F0BECA8");                    // OpenToshi's ResetComponent

    // Load and free sm_pData.
    static void InitialiseData() __asm__("fn_7F0BEBB0");
    static void DeinitialiseData() __asm__("fn_7F0BEC6C");
    // Can a character stand on the object?
    static TBOOL IsStandableCollisionObject(TUnk7F082750 *a_pObject, const TVector4 &a_rcNormal) __asm__("fn_7F0C1964");
    // The point of the segment closest to a_rcPoint; TFALSE if it is off the
    // segment.
    static TBOOL GetClosestPointOnSegment2D(const TVector2 &a_rcStart, const TVector2 &a_rcEnd, const TVector2 &a_rcPoint,
                                            TVector2 &a_rvOut) __asm__("fn_7F0BEF88");

    void StopImmediate() __asm__("fn_7F0C08B0");
    // Moves towards the goal: 0 can't, 3 arrived or on its way, 2 an entity is
    // in the way.
    TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType) __asm__("fn_7F0C10C0");
    // Is it on the ground, or nearer to it than a_fDistance?
    TBOOL IsOnGround(TFLOAT a_fDistance) __asm__("fn_7F0BF3E0");
    void SetAcceleration(const TVector4 &a_rcValue) __asm__("fn_7F0C1148");
    void SetVelocity(const TVector4 &a_rcVelocity) __asm__("fn_7F0C1170");
    TFLOAT GetGravity() __asm__("fn_7F0C1214");
    // Throws it: it can't steer for a_fTime, and slows down by a_fDrag.
    void Launch(const TVector4 &a_rcVelocity, TFLOAT a_fTime, TFLOAT a_fDrag, TBOOL a_bFace) __asm__("fn_7F0C11A0");
    // Puts the entity at a_rcPosition, facing the way it moved.
    void MoveTo(const TVector4 &a_rcPosition) __asm__("fn_7F0C000C");

    const TVector4 &GetVelocity() const TSTRIPPED;
    void SetFacing(const TVector4 &a_rcFacing) TSTRIPPED;
    TFLOAT GetCurrentSpeed() const TSTRIPPED;
    const TVector4 &GetDesiredFacing() const TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    void SetCustomGravity(TFLOAT a_fGravity) TSTRIPPED;
    void SetCustomTraction(const TVector4 &a_rcTraction) TSTRIPPED;
    void SetCustomFriction(const TVector4 &a_rcFriction) TSTRIPPED;
    // Is it thrown, and still moving?
    TBOOL IsLaunched() const TSTRIPPED;

    static Data *sm_pData __asm__("lbl_80135518");
    static TTRB *sm_pTRB __asm__("lbl_8013551C");

private:
    ABaseEntity *GetEntity() const TSTRIPPED;
    TINT WalkToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0C0980");
    TINT ClimbToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0C0BB0");
    TINT JumpToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0C0CAC");
    TINT FlyToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0C0E70");
    TBOOL FindGroundContact(TFLOAT a_fTolerance, GroundContactInfo *a_pContact) __asm__("fn_7F0BF0B0");
    const TVector4 &GetTraction() __asm__("fn_7F0C1244");
    const TVector4 &GetFriction() __asm__("fn_7F0C12AC");
    void UpdateTouches(TFLOAT a_fDeltaTime) __asm__("fn_7F0BECF8");
    void UpdateGroundContact(TFLOAT a_fDeltaTime) __asm__("fn_7F0BEE94");
    void UpdateCharacterMovement(TFLOAT a_fDeltaTime) __asm__("fn_7F0BF408");
    void UpdateAIWalk(TFLOAT a_fDeltaTime) __asm__("fn_7F0C0690");
    void UpdateAIJump(TFLOAT a_fDeltaTime) __asm__("fn_7F0C06B0");
    void UpdateAIFly(TFLOAT a_fDeltaTime) __asm__("fn_7F0C04B0");
    void UpdateAIClimb(TFLOAT a_fDeltaTime) __asm__("fn_7F0C0738");
    // Pushes the entity out of an entity it overlaps, the shortest way.
    void ResolveAABBCollisions() __asm__("fn_7F0C1314");
    // Tries the a_riAttempt-th way out of what it is stuck in; -1 once free.
    void TryUnStick(TINT &a_riAttempt) __asm__("fn_7F0C1758");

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
    TUnk7F0C9FFC m_oTouched; // 0x90
    TFLOAT m_fCurrentSpeed;           // 0x280
    TVector4 m_vFacing; // 0x290
    TVector4 m_vDesiredFacing;        // 0x2A0
    TFLOAT m_fLaunchTime;             // 0x2B0
    TFLOAT m_fLaunchDrag;             // 0x2B4
    TINT m_iMoveType;                 // 0x2B8
    AAIJumpTrajectory m_oJump; // 0x2C0
    TUnk7F14ADCC m_oClimb; // 0x380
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

inline ABaseEntity *TUnk7F0BE9A4::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

inline const TVector4 &TUnk7F0BE9A4::GetVelocity() const { return m_vVelocity; }
inline void TUnk7F0BE9A4::SetCustomGravity(TFLOAT a_fGravity)
{
    m_fCustomGravity = a_fGravity;
    m_uiFlags |= 1;
}

inline void TUnk7F0BE9A4::SetCustomTraction(const TVector4 &a_rcTraction)
{
    m_vCustomTraction = a_rcTraction;
    m_uiFlags |= 2;
}

inline void TUnk7F0BE9A4::SetCustomFriction(const TVector4 &a_rcFriction)
{
    m_vCustomFriction = a_rcFriction;
    m_uiFlags |= 4;
}

inline TBOOL TUnk7F0BE9A4::IsLaunched() const
{
    return m_fLaunchTime > 0.0f && m_vVelocity.MagnitudeSq() > 0.0f;
}

inline void TUnk7F0BE9A4::SetFacing(const TVector4 &a_rcFacing) { m_vFacing = a_rcFacing; }
inline TFLOAT TUnk7F0BE9A4::GetCurrentSpeed() const { return m_fCurrentSpeed; }
inline const TVector4 &TUnk7F0BE9A4::GetDesiredFacing() const { return m_vDesiredFacing; }
inline TBOOL TUnk7F0BE9A4::IsFlagged(TUINT a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }

// The surface with a collision group's number, and the one of everything else
// (OpenToshi's CollisionSurfaces, game/ACollisionSurfaces.cpp).
const TUnk7F0BE9A4::Surface *Unk7F086C1C(TINT a_iSurface) __asm__("fn_7F086C1C");
const TUnk7F0BE9A4::Surface *Unk7F086C60();

#endif
