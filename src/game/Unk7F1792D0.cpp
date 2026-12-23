// Unit 0x7F1792D0-0x7F17940C: the GameCube's start-up code: the SDK's
// systems and the main heap.

#include <new>
#include "toshi/TMemory.h"

// Nintendo's SDK (names as in its headers, from what the calls do).
extern "C" {
void fn_8001248C(); // OSInit
void fn_8001FCC4(); // DVDInit
void fn_80024328(); // VIInit
void fn_80026BF8(); // PADInit
void fn_8003295C();
void fn_80014BF8(const TCHAR *a_szFormat, ...); // OSReport
TUINT fn_800137D8(TUINT a_uiArenaLo, TUINT a_uiArenaHi, TINT a_iMaxHeaps); // OSInitAlloc
TINT fn_80013848(TUINT a_uiArenaLo, TUINT a_uiArenaHi);                    // OSCreateHeap
TINT fn_800137C8(TINT a_iHeap);                                            // OSSetCurrentHeap
TUINT fn_80013C14();                                                       // OSGetArenaHi
TUINT fn_80013C1C();                                                       // OSGetArenaLo
void fn_80013C2C(TUINT a_uiArenaLo);                                       // OSSetArenaLo
}

// The memory functions something in libsn or the SDK uses.
extern void *(*lbl_80135EF0)(TUINT a_uiSize) __asm__("lbl_80135EF0");
extern void (*lbl_80135EF4)(void *a_pMem) __asm__("lbl_80135EF4");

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
void fn_7F1792D0() __asm__("fn_7F1792D0");
void fn_7F1792D0()
{
    fn_80013C1C();
    fn_80013C14();
    TUINT uiArenaLo = fn_80013C1C();
    TUINT uiArenaHi = fn_80013C14();
    uiArenaLo = fn_800137D8(uiArenaLo, uiArenaHi, 1);
    fn_80013C2C(uiArenaLo);
    uiArenaLo = (uiArenaLo + 0x1F) & ~0x1F;
    uiArenaHi = uiArenaHi & ~0x1F;
    fn_800137C8(fn_80013848(uiArenaLo, uiArenaHi));
    fn_80013C2C(uiArenaHi);
}

void *fn_7F179344(TUINT a_uiSize) __asm__("fn_7F179344");
void *fn_7F179344(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

void fn_7F179370() __asm__("fn_7F179370");
void fn_7F179370()
{
    fn_8001248C();
    fn_80014BF8("\nGCInit...\n====================\n");
    OSInitFastCast();
    fn_8001FCC4();
    fn_80024328();
    fn_80026BF8();
    fn_8003295C();
    fn_7F1792D0();
    lbl_80135EF0 = fn_7F179344;
    lbl_80135EF4 = TFree;
    fn_80014BF8("\nGCInit Done...\n====================\n");
}
