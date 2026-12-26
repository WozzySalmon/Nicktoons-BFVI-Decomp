#ifndef GAME_AAIMOVEPROBE_H
#define GAME_AAIMOVEPROBE_H

#include "game/ACollisionFunctor.h"
#include "game/AEntityComponent.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class AGndMotorComponent;

// AAIMoveProbe's collision callbacks: the base's own. Its vtable is this
// unit's own copy (all its functions are inline or declared elsewhere).
class AMoveProbeFunctor : public ACollisionFunctor {
public:
    inline virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
        __asm__("PreFilterSweptAABBPoly__17ACollisionFunctorRC8TVector4PC8TVector4");
};

// Tests whether an AI character can make a move (OpenToshi's), 0x14 bytes:
// walking (the box is swept along the ground step by step), jumping, flying
// and climbing. What blocks the move goes to the path finding component's
// obstruction. Code in game/AAIMoveProbe.cpp.
class AAIMoveProbe : public AEntityComponent, public AMoveProbeFunctor {
public:
    // 0-4 block the move.
    enum PROBERESULT {
        PROBERESULT_None = 0,
        PROBERESULT_PushableObject = 1,
        PROBERESULT_Object = 2,
        PROBERESULT_Wall = 3,
        PROBERESULT_NoGround = 4,
        PROBERESULT_Clear = 5
    };

    // The probes' flags
    enum {
        FLAG_IgnoreAI = 0x2,
        FLAG_IgnoreEntities = 0x4,
        FLAG_IgnoreWorld = 0x8,
        FLAG_IgnoreCharacters = 0x20
    };

    AAIMoveProbe(ABaseEntity *a_pEntity);
    virtual ~AAIMoveProbe();
    virtual void ResetComponent(); // OpenToshi's ResetComponent

    // Make and delete the pool of hit lists.
    static void Init();
    static void Destroy();

    TINT CheckGroundMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags);
    TINT CheckClimbMove(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TUINT a_uiFlags);
    // A jump along an AAIJumpTrajectory.
    TINT CheckJumpMove(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TUINT a_uiFlags);
    // The entity's box swept straight along; 0: it hits the terrain.
    TINT CheckFlyMove(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TUINT a_uiFlags);

private:
    TINT SteppedGroundTest(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TFLOAT a_fUnused1, TFLOAT a_fStepHeight,
                           TFLOAT a_fUnused2, TUINT a_uiFlags);
    void ResetObstruction();

    ABaseEntity *GetEntity() const TSTRIPPED;

    // 0xC: ACollisionFunctor's vtable
    AGndMotorComponent *m_pMotor; // 0x10
};

inline ABaseEntity *AAIMoveProbe::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

#endif
