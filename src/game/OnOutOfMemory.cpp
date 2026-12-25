// What happens when the memory runs out.
#include "toshi/TMemory.h"
#include "game/GXColor.h"

// Shows the message on the whole screen and stops.
void OSFatal(GXColor a_oText, GXColor a_oBack, const TCHAR *a_szMessage) __asm__("OSFatal");
extern "C" int sprintf(char *a_szBuffer, const char *a_szFormat, ...) __asm__("fn_80007FF0");

// For TMemory: no block is large enough.
void OnOutOfMemory(TMemory::MemBlock *a_pMemBlock, TUINT a_uiSize, TUINT a_uiAlignment)
{
    TCHAR szMessage[0x800];
    sprintf(szMessage, "oh no! >:(\nOut of memory on block [%s]\nAlloc size [%d]\nAlignment [%d]", a_pMemBlock->m_szName, a_uiSize, a_uiAlignment);
    GXColor oBack = { 0, 0, 255, 0 };
    GXColor oText = { 255, 255, 255, 0 };
    OSFatal(oText, oBack, szMessage);
}
