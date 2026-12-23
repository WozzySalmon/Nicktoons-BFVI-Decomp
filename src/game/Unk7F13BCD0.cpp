// TUnk7F13BCD0, a GUI element with a text for each pickup type.
#include <new>
#include "game/TUnk7F13BCD0.h"
#include "toshi/TMemory.h"

TUnk7F13BCD0::~TUnk7F13BCD0()
{
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].m_oText.RemoveSelf();
}

void TUnk7F13BCD0::Tick(TFLOAT a_fDeltaTime) {}

// Left out by the linker; its constants are still there.
static TSTRIPPED TFLOAT TUnk7F13BCD0_Stripped(TINT a_iIndex)
{
    return a_iIndex * 80.0f;
}
