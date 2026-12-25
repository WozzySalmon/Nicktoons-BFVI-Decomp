#ifndef GAME_ABUILDPATHJOBQUEUE_H
#define GAME_ABUILDPATHJOBQUEUE_H

#include "game/ABuildPathJob.h"
#include "game/AJobQueue.h"

// The queue of the path builds of the AI (OpenToshi's), with 64 jobs of its
// own (0x2420 bytes). Code in game/ABuildPathJob.cpp.
class ABuildPathJobQueue : public AJobQueue {
public:
    enum { MAX_JOBS = 64 };

    ABuildPathJobQueue();
    virtual ~ABuildPathJobQueue() { DestroyFreeLists(); }
    virtual void InitFreeLists();

    ABuildPathJob *AddNewJob(AAINavigator *a_pNavigator, const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius,
                             TBOOL a_bUnused, const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer);

    static ABuildPathJobQueue *GetBuildPathJobQueue() TSTRIPPED;

    ABuildPathJob m_aJobs[MAX_JOBS]; // 0x20
};

inline ABuildPathJobQueue *ABuildPathJobQueue::GetBuildPathJobQueue() { return static_cast<ABuildPathJobQueue *>(ms_Instance); }

#endif
