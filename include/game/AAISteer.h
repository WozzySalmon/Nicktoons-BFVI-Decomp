#ifndef GAME_AAISTEER_H
#define GAME_AAISTEER_H

#include "game/AAIMoveSolver.h"
#include "game/AAIWaypoint.h"
#include "game/AIMoveGoal.h"
#include "game/AStack.h"
#include "game/TUnk7F0C4B38.h"
#include "toshi/TVector4.h"

class ABaseEntity;

// Steers an AI character around what blocks its move (OpenToshi's AAISteer,
// 0xE0 bytes). Free directions (suggestions) and blocked ones (constraints)
// around the wanted facing are probed and handed to an AAIMoveSolver; the
// solution becomes a temporary waypoint. Code in game/Unk7F148E00.cpp.
class AAISteer : public TUnk7F0C4B38 {
public:
    AAISteer(void *a_pEntity);
    virtual ~AAISteer();
    virtual void Unk7F0C4B90(); // OpenToshi's ResetComponent

    // A waypoint that steers around what blocks the move to a_rcGoal
    // (TNULL when nothing does).
    AAIWaypoint *AttemptSteer(TFLOAT a_fDeltaTime, const AIMoveGoal_t &a_rcGoal);
    // The debug render, compiled out (empty and out of line here).
    void RenderConstraints();

private:
    TBOOL IsSolveable(ABaseEntity *a_pBlocker, const AIMoveGoal_t &a_rcGoal);
    void AdjustSuggestions();
    TBOOL ProbeYaw(TFLOAT a_fYaw, TFLOAT a_fSpan, const TVector4 &a_rcPosition, TFLOAT a_fDistance, TFLOAT a_fWeight);
    void AddMoveConstraints(TFLOAT a_fDistance);
    void AddWorldConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance);
    void AddNPCConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance);

    ABaseEntity *GetEntity() const TSTRIPPED;

    AAIMoveSolver m_oSolver;                      // 0xC
    AAIMoveSolver::ConstraintList m_lSuggestions; // 0x3C
    TVector4 m_vToGoal __attribute__((aligned(16))); // 0x60
    TUINT8 m_uiBlockerSide;                       // 0x70: AAIMoveSolver::SIDE of m_pBlocker
    ABaseEntity *m_pBlocker;                      // 0x74: the entity that blocks the move
    ABaseEntity *m_pLastBlocker;                  // 0x78: m_pBlocker of the last solution
    TFLOAT m_fLastSolution;                       // 0x7C
    AStack<ABaseEntity *, 20> m_lMovingBlockers;  // 0x80
};

inline ABaseEntity *AAISteer::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

#endif
