#ifndef TOSHI_TRESETMONITOR_H
#define TOSHI_TRESETMONITOR_H

#include "toshi/TSingleton.h"

class TResetThread;

// Watches for a console reset (toshi/TResetMonitor.cpp), 0xC bytes: AApplication
// makes it with its exit function, and the game's loading loops call
// ExitOnReset, which exits when the reset thread has seen the button
// pressed and released.
class TResetMonitor : public TSingleton<TResetMonitor> {
public:
    TResetMonitor(void (*a_fnExit)());
    ~TResetMonitor();
    // Calls the exit function if a reset was seen; the argument is unused.
    void ExitOnReset(TINT a_iUnused);
    // Whether a reset was seen. Its callers pass 1, which it doesn't use.
    TBOOL IsReset(TINT a_iUnused);

    void (*m_fnExit)();       // 0x4
    TResetThread *m_pThread;  // 0x8
};

#endif
