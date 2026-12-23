#ifndef GAME_AJOBQUEUE_H
#define GAME_AJOBQUEUE_H

#include "game/AJob.h"

// A queue of jobs run one at a time (OpenToshi's), 0x20 bytes. The instance
// builds the paths of the AI (ABuildPathJobQueue). Code in
// game/AJobQueue.cpp.
class AJobQueue {
public:
    AJobQueue();
    virtual ~AJobQueue();
    virtual void InitFreeLists() = 0;

    void DestroyFreeLists();
    void Update(TFLOAT a_fDeltaTime);
    // Gives a finished (or running) job back to the free list.
    void RemoveJob(AJob *a_pJob);

    static AJobQueue *GetInstance() TSTRIPPED;

    static AJobQueue *ms_Instance;

    T2DList<AJob> m_FreeJobs;    // 0x0
    T2DList<AJob> m_PendingJobs; // 0x8
    T2DList<AJob> m_DoneJobs;    // 0x10: until their owner calls SetDone
    AJob *m_pCurrentJob;         // 0x18
    // 0x1C: vtable
};

inline AJobQueue *AJobQueue::GetInstance() { return ms_Instance; }

#endif
