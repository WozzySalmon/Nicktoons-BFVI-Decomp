#ifndef TOSHI_TLOADINGCALLBACK_H
#define TOSHI_TLOADINGCALLBACK_H

#include "toshi/Defines.h"

// Calls a function while something slow is loading, so that the other threads
// and the loading screen get their turn (8 bytes). Code in toshi/TLoadingCallback.cpp.
class TLoadingCallback {
public:
    typedef void (*t_Callback)();

    TLoadingCallback(t_Callback a_fnCallback);
    ~TLoadingCallback();
    void InvokeCallback();

    static TLoadingCallback *ms_pInstance;

    // The empty first word (what it is for is unknown).
    TINT m_iUnused00;           // 0x0
    t_Callback m_fnCallback; // 0x4
};

#endif
