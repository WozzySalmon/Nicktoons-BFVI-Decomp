// Unit 0x7F168B10-0x7F168BD4: TDebug.
#include <new>
#include <stdarg.h>
#include "toshi/TDebug.h"

// SN's C library and Nintendo's SDK (main.dol): vsprintf and OSReport.
extern "C" TINT vsprintf(TCHAR *a_szBuffer, const TCHAR *a_szFormat, va_list a_vArgs) __asm__("fn_80008228");
extern "C" void OSReport(const TCHAR *a_szFormat, ...);

TCHAR TDebug::ms_szScratchMem[0x400];

void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...)
{
    TCHAR *pBuffer = TDebug::ms_szScratchMem;
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    vsprintf(pBuffer, a_szFormat, vArgs);
    OSReport("%s", pBuffer);
}
