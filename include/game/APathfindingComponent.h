#ifndef GAME_APATHFINDINGCOMPONENT_H
#define GAME_APATHFINDINGCOMPONENT_H

#include "game/AAIMoveProbe.h"
#include "game/AEntityComponent.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class AAINavigator;
class AAIPathFinder;
class AAISteer;
class ACollisionObject;
class AGndMotorComponent;

// The path finding of an AI character (OpenToshi's), 0x50 bytes: ticks its
// move probe, steering, path finder and navigator. ABaseEntity's
// GetPathfinding returns it. Code in game/APathfindingComponent.cpp.
class APathfindingComponent : public AEntityComponent {
public:
    // m_uiFlags: how the character can move
    enum {
        FLAG_Walk = 1,
        FLAG_Jump = 2,
        FLAG_DoubleJump = 4,
        FLAG_Fly = 8,
        FLAG_Climb = 0x10,
        FLAG_Triangulate = 0x20,
        FLAG_Network = 0x40,
        FLAG_NoJump = 0x80 // no jumps
    };

    // What blocks the move.
    struct Obstruction {
        void Reset();

        ACollisionObject *m_pObject; // 0x0
        TVector4 m_vNormal; // 0x10
    };

    APathfindingComponent(ABaseEntity *a_pEntity, AGndMotorComponent *a_pMotor);
    virtual ~APathfindingComponent();
    virtual void Tick(TFLOAT a_fDeltaTime); // OpenToshi's Tick
    virtual void ResetComponent();                    // OpenToshi's ResetComponent

    TBOOL IsFlagged(TUINT8 a_uiFlag) const TSTRIPPED;
    void SetFlag(TUINT8 a_uiFlag) TSTRIPPED;

    ABaseEntity *GetEntity() const TSTRIPPED;
    // Can it jump now?
    TBOOL CanJump() const TSTRIPPED;
    TINT GetCollisionFlags() const TSTRIPPED;
    // AAIMoveProbe's, with a_iFlags from now on.
    TINT CheckGroundMove(const TVector4 &a_rcStart, TVector4 &a_rvGoal, TINT a_iFlags) TSTRIPPED;
    AGndMotorComponent *GetMotor() const TSTRIPPED;
    AAIMoveProbe *GetMoveProbe() const TSTRIPPED;
    AAISteer *GetSteer() const TSTRIPPED;
    AAIPathFinder *GetPathFinder() const TSTRIPPED;
    AAINavigator *GetNavigator() const TSTRIPPED;
    Obstruction &GetObstruction() TSTRIPPED;

    AGndMotorComponent *m_pMotor;       // 0xC
    AAIMoveProbe *m_pMoveProbe;   // 0x10
    AAISteer *m_pSteer;           // 0x14
    AAIPathFinder *m_pPathFinder; // 0x18
    AAINavigator *m_pNavigator;   // 0x1C
    TINT m_iCollisionFlags;       // 0x20
    TUINT8 m_uiFlags;             // 0x24
    TFLOAT m_fJumpSpeed;              // 0x28
    Obstruction m_oObstruction;   // 0x30
};

inline TBOOL APathfindingComponent::IsFlagged(TUINT8 a_uiFlag) const
{
    return (m_uiFlags & a_uiFlag) != 0;
}

inline void APathfindingComponent::SetFlag(TUINT8 a_uiFlag)
{
    m_uiFlags |= a_uiFlag;
}

inline ABaseEntity *APathfindingComponent::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

inline TBOOL APathfindingComponent::CanJump() const
{
    return IsFlagged(FLAG_Jump) && !IsFlagged(FLAG_NoJump);
}

inline TINT APathfindingComponent::GetCollisionFlags() const
{
    return m_iCollisionFlags;
}

inline TINT APathfindingComponent::CheckGroundMove(const TVector4 &a_rcStart, TVector4 &a_rvGoal, TINT a_iFlags)
{
    m_iCollisionFlags = a_iFlags;
    return m_pMoveProbe->CheckGroundMove(a_rcStart, a_rvGoal, a_iFlags);
}

inline AGndMotorComponent *APathfindingComponent::GetMotor() const
{
    return m_pMotor;
}

inline AAIMoveProbe *APathfindingComponent::GetMoveProbe() const
{
    return m_pMoveProbe;
}

inline AAISteer *APathfindingComponent::GetSteer() const
{
    return m_pSteer;
}

inline AAINavigator *APathfindingComponent::GetNavigator() const
{
    return m_pNavigator;
}

inline AAIPathFinder *APathfindingComponent::GetPathFinder() const
{
    return m_pPathFinder;
}

inline APathfindingComponent::Obstruction &APathfindingComponent::GetObstruction()
{
    return m_oObstruction;
}

#endif
