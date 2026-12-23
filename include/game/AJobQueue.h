#ifndef GAME_AJOBQUEUE_H
#define GAME_AJOBQUEUE_H

#include "game/AJob.h"

// A queue of jobs run one at a time (OpenToshi's). The instance builds the
// paths of the AI (ABuildPathJobQueue).
class AJobQueue {
public:
    AJobQueue() __asm__("fn_7F0220D4");
    virtual ~AJobQueue();

    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02218C");
    // Gives a finished (or running) job back to the free list.
    void RemoveJob(AJob *a_pJob) __asm__("fn_7F0222D8");

    static AJobQueue *GetInstance() { return ms_Instance; }

    static AJobQueue *ms_Instance;

    TUINT8 m_aUnk00[0x1C];
    // 0x1C: vtable
};

#endif
