#ifndef TOSHI_TSEMAPHORE_H
#define TOSHI_TSEMAPHORE_H

#include "toshi/Defines.h"

// Toshi's semaphore (names as in OpenBarnyard). On the GameCube it holds an
// OSSemaphore (0xC bytes). The code is in src/toshi/TString.cpp.
class TSemaphore {
public:
    TBOOL Create(TINT a_iInitCount, TINT a_iMaxCount) __asm__("fn_7F1788C8"); // OSInitSemaphore
    TBOOL Destroy();
    TBOOL Signal() __asm__("fn_7F1788F4"); // OSSignalSemaphore
    TBOOL Wait();   // OSWaitSemaphore
    TBOOL Poll();   // OSTryWaitSemaphore

    TUINT m_oSemaphore[0xC / 4]; // OSSemaphore
};

#endif
