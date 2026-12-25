// Unit 0x7F1792D0-0x7F17940C: the GameCube's start-up code: the SDK's
// systems and the main heap.

#include <new>
#include "toshi/TMemory.h"

// Nintendo's SDK (names as in its headers, from what the calls do).
extern "C" {
void OSInit() __asm__("fn_8001248C");
void DVDInit();
void VIInit();
void PADInit();
void CARDInit();
void OSReport(const TCHAR *a_szFormat, ...);
TUINT OSInitAlloc(TUINT a_uiArenaLo, TUINT a_uiArenaHi, TINT a_iMaxHeaps);
TINT OSCreateHeap(TUINT a_uiArenaLo, TUINT a_uiArenaHi);
TINT OSSetCurrentHeap(TINT a_iHeap);
TUINT OSGetArenaHi();
TUINT OSGetArenaLo();
void OSSetArenaLo(TUINT a_uiArenaLo);
}

// The memory functions something in libsn or the SDK uses.
extern void *(*g_cbSystemAlloc)(TUINT a_uiSize);
extern void (*g_cbSystemFree)(void *a_pMem);

// The SDK's OSInitFastCast (an inline function of its headers): the
// quantisation registers for loading and storing 8 and 16-bit integers as
// floats.
static inline void OSInitFastCast()
{
    asm volatile("li 3,4\n\t"
                 "oris 3,3,4\n\t"
                 "mtspr 914,3\n\t"
                 "li 3,5\n\t"
                 "oris 3,3,5\n\t"
                 "mtspr 915,3\n\t"
                 "li 3,6\n\t"
                 "oris 3,3,6\n\t"
                 "mtspr 916,3\n\t"
                 "li 3,7\n\t"
                 "oris 3,3,7\n\t"
                 "mtspr 917,3"
                 :
                 :
                 : "r3");
}

// Gives the whole arena to one SDK heap.
void InitialiseHeap();
void InitialiseHeap()
{
    OSGetArenaLo();
    OSGetArenaHi();
    TUINT uiArenaLo = OSGetArenaLo();
    TUINT uiArenaHi = OSGetArenaHi();
    uiArenaLo = OSInitAlloc(uiArenaLo, uiArenaHi, 1);
    OSSetArenaLo(uiArenaLo);
    uiArenaLo = (uiArenaLo + 0x1F) & ~0x1F;
    uiArenaHi = uiArenaHi & ~0x1F;
    OSSetCurrentHeap(OSCreateHeap(uiArenaLo, uiArenaHi));
    OSSetArenaLo(uiArenaHi);
}

void *AllocateMemory(TUINT a_uiSize);
void *AllocateMemory(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

void InitialiseGC();
void InitialiseGC()
{
    OSInit();
    OSReport("\nGCInit...\n====================\n");
    OSInitFastCast();
    DVDInit();
    VIInit();
    PADInit();
    CARDInit();
    InitialiseHeap();
    g_cbSystemAlloc = AllocateMemory;
    g_cbSystemFree = TFree;
    OSReport("\nGCInit Done...\n====================\n");
}
