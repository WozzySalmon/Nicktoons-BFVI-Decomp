#ifndef TOSHI_TMUTEX_H
#define TOSHI_TMUTEX_H

#include "toshi/Defines.h"

// Toshi's mutex (names as in OpenBarnyard). On the GameCube it holds an
// OSMutex (0x18 bytes). The code is in src/toshi/TString.cpp.
class TMutex {
public:
    enum {
        FLAG_NO_WAIT = 1, // Lock only tries (OSTryLockMutex)
    };

    TBOOL Create() __asm__("fn_7F178964"); // OSInitMutex
    TBOOL Destroy() __asm__("fn_7F178988"); // returns TTRUE
    TBOOL Lock(TUINT a_uiFlags = 0) __asm__("fn_7F178990");    // OSLockMutex or OSTryLockMutex
    TBOOL Unlock() __asm__("fn_7F1789D4");                     // OSUnlockMutex

    TUINT m_oMutex[0x18 / 4]; // OSMutex
};

// Locks a mutex for as long as it lives (as in OpenBarnyard). The constructor
// and destructor are inline; Create and Destroy are out of line
// (src/toshi/TMutexLock.cpp). Create isn't the constructor: it returns Lock()'s
// result, not `this`, and Destroy is called without an in-charge flag.
class TMutexLock {
public:
    TMutexLock(TMutex *a_pMutex) { Create(a_pMutex); }
    ~TMutexLock() { Destroy(); }

    void Create(TMutex *a_pMutex);
    void Destroy();

    TMutex *m_pMutex;
};

#endif
