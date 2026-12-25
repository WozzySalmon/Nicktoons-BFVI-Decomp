#ifndef TOSHI_TDEBUG_H
#define TOSHI_TDEBUG_H

#include "toshi/Defines.h"

// The debug output. The original keeps the buffer where static members of
// classes go, so it is one; the names are ours (OpenBarnyard: TDebug_ScratchMem).
class TDebug {
public:
    static TCHAR ms_szScratchMem[0x400];
};

// Formats into the scratch buffer and writes it to the debug output (OSReport). As
// OpenBarnyard's.
void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...);

#endif
