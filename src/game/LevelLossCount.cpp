#include <new>
#include "toshi/Defines.h"

// How often the players lost in this level, at most 4.
TINT g_iNumLosses = 0;

// Removed functions; only their numbers are left.
static TSTRIPPED TFLOAT Unk7F08C204_Stripped1() { return 0.0f; }
static TSTRIPPED TFLOAT Unk7F08C204_Stripped2() { return -1.0f; }

void AddLevelLoss()
{
    if (g_iNumLosses <= 3)
        g_iNumLosses++;
}
