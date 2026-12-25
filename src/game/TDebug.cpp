// Unit 0x7F168B10-0x7F168BD4: TDebug.
#include <new>
#include <stdarg.h>
#include "toshi/TDebug.h"

// SN's C library and Nintendo's SDK (main.dol): vsprintf and OSReport.
extern "C" TINT fn_80008228(TCHAR *a_szBuffer, const TCHAR *a_szFormat, va_list a_vArgs);
extern "C" void fn_80014BF8(const TCHAR *a_szFormat, ...);

// The scratch buffer (OpenBarnyard's TDebug_ScratchMem); TString16 uses it too.
extern TCHAR g_szDebugPrintBuffer[0x400];

void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...)
{
    TCHAR *pBuffer = g_szDebugPrintBuffer;
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    fn_80008228(pBuffer, a_szFormat, vArgs);
    fn_80014BF8("%s", pBuffer);
}
