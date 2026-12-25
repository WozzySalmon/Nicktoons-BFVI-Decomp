#ifndef GAME_AAINAVIGATOR_H
#define GAME_AAINAVIGATOR_H

#include "game/AIMoveGoal.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityComponent.h"
#include "toshi/TVector4.h"

class AAILink;
class AAIPath;
class AAIPathFinder;
class AAIWaypoint;
class ABuildPathJob;

// Moves an AI character along its path (OpenToshi's AAINavigator), 0x100
// bytes: a job of the path queue finds the path from the ground
// (BuildPathCheckGround), the local probes (BuildPathLocal) or the AI
// network (BuildPathNetwork); the tick then pushes the ground motor to each
// waypoint in turn. Code in game/AAINavigator.cpp.
class AAINavigator : public AEntityComponent {
public:
    enum STATE {
        STATE_None,
        STATE_Moving,
        STATE_Finished // m_eResult
    };

    enum RESULT {
        RESULT_Reached,
        RESULT_Failed,
        RESULT_None
    };

    // How the ground under the goal is used (BuildPathCheckGround)
    enum eGroundGoal {
        GROUNDGOAL_Keep,
        GROUNDGOAL_Ground // moved onto the ground under it
    };

    // Which path is built: the current one or the other one (an auxiliary
    // path, ActivateAuxPath)
    enum eDoubleBuffer {
        DOUBLEBUFFER_Current,
        DOUBLEBUFFER_Other
    };

    // The start and goal of a path build job
    struct BuildPathState {
        TVector4 m_vStart; // 0x00
        TVector4 m_vGoal;  // 0x10
    };

    AAINavigator(ABaseEntity *a_pEntity);
    virtual ~AAINavigator();
    virtual void Tick(TFLOAT a_fDeltaTime); // OpenToshi's Tick
    virtual void ResetComponent();                    // OpenToshi's ResetComponent

    void ClearGoal(TBOOL a_bStopMotor);
    TBOOL BuildPathCheckGround(BuildPathState &a_rState, const TVector4 &a_rvGoal, TINT a_eGroundGoal);
    TBOOL BuildPathLocal(BuildPathState &a_rState, TFLOAT a_fRadius, const TVector4 *a_pFacing, TINT a_eDoubleBuffer);
    TBOOL BuildPathNetwork(BuildPathState &a_rState, TFLOAT a_fRadius, const TVector4 *a_pFacing, TINT a_eDoubleBuffer);
    // TTRUE while it moves, else turns to a_rvFacing.
    TBOOL FaceDirection(const TVector4 &a_rvFacing);
    // Not moving, or the end of the path is within a_fDistance of the entity.
    TBOOL IsNearEndGoal(TFLOAT a_fDistance);
    TBOOL GetEndGoal(TVector4 &a_rvOutGoal);
    // Adds a path build job to the queue.
    ABuildPathJob *BuildPath(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius, TBOOL a_bUnused,
                    const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer);
    // Makes the other (auxiliary) path the current one and follows it.
    void ActivateAuxPath();
    TINT GetState() const TSTRIPPED;
    TINT GetResult() const TSTRIPPED;
    TBOOL IsMoving() const TSTRIPPED;
    // How it moves to the current waypoint (AIMoveGoal_t's).
    TINT GetMoveType() const TSTRIPPED;
    TBOOL IsOtherPathValid() const TSTRIPPED;
    // Makes both paths invalid.
    void InvalidatePaths();

private:
    void SetGoalWaypoint(AAIWaypoint *a_pWaypoint, AAIPath *a_pPath, const TVector4 *a_pFacing);
    void OnReachedGoal();
    TBOOL AttemptSteer(TFLOAT a_fDeltaTime);
    void CheckProgress();
    // Debug functions, compiled out (empty and out of line here). The first
    // two draw the waypoints and the goal.
    void Unk7F146AAC();
    void Unk7F146AB0();
    void Unk7F146AB4(const TVector4 &a_rvGoal, TINT a_iUnused);

    ABaseEntity *GetEntity() const TSTRIPPED;
    AAIPath *CurrentPath() const TSTRIPPED;
    void SetCurrentPathInvalid(TBOOL a_bInvalid) TSTRIPPED;

    TINT m_eState;                    // 0x0C: STATE
    AAIWaypoint *m_pCurrentWaypoint;  // 0x10
    AAILink *m_pCurrentLink;          // 0x14: the network link to the current waypoint
    AIMoveGoal_t m_CurrentGoal;       // 0x20
    AIMoveGoal_t m_SteerGoal;         // 0x50: the goal before AttemptSteer
    TINT m_eResult;                   // 0x80: RESULT
    AAIPathFinder *m_pPathFinder;     // 0x84
    AGndMotorComponent *m_pMotor;           // 0x88
    TFLOAT m_fUnused8C;                  // 0x8C
    TUINT8 m_aUnk90[0x30];            // 0x90
    TFLOAT m_fSteerEndTime;           // 0xC0
    TUINT8 m_uiFlags;                 // 0xC4: 1 while steering
    TVector4 m_vLastPosition; // 0xD0
    TFLOAT m_fStuckTime;              // 0xE0
    AAIPath *m_apPaths[2];            // 0xE4
    TINT m_iCurrentPath;              // 0xEC
    TBOOL m_abPathInvalid[2];         // 0xF0: the path has to be built again
};

inline ABaseEntity *AAINavigator::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

inline AAIPath *AAINavigator::CurrentPath() const
{
    return m_apPaths[m_iCurrentPath];
}

inline void AAINavigator::SetCurrentPathInvalid(TBOOL a_bInvalid)
{
    m_abPathInvalid[m_iCurrentPath] = a_bInvalid;
}

inline TINT AAINavigator::GetState() const
{
    return m_eState;
}

inline TINT AAINavigator::GetMoveType() const
{
    return m_CurrentGoal.m_eMoveType;
}

inline TINT AAINavigator::GetResult() const
{
    return m_eResult;
}

// Moving, or stopped with a result not read yet.
inline TBOOL AAINavigator::IsMoving() const
{
    return m_eState == STATE_Moving || m_eState == STATE_Finished;
}

inline TBOOL AAINavigator::IsOtherPathValid() const
{
    return !m_abPathInvalid[m_iCurrentPath == 0 ? 1 : 0];
}

#endif
