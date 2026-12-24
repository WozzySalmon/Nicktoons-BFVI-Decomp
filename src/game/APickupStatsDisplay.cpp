// APickupStatsDisplay, a GUI element with a text for each pickup type.
#include <new>
#include "game/APickupStatsDisplay.h"
#include "toshi/TMemory.h"

APickupStatsDisplay::~APickupStatsDisplay()
{
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].m_oText.RemoveSelf();
}

void APickupStatsDisplay::Tick(TFLOAT a_fDeltaTime) {}

// Left out by the linker; its constants are still there.
static TSTRIPPED TFLOAT APickupStatsDisplay_Stripped(TINT a_iIndex)
{
    return a_iIndex * 80.0f;
}
