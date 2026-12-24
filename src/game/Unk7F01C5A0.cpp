// Unit 0x7F01C5A0-0x7F01C6B8: the sound manager's reverb
// (include/game/TUnk7F01C5A0.h).
#include <new>
#include "game/TUnk7F01C5A0.h"

// The presets' names. Nothing uses them.
const TCHAR *g_aszReverbPresets[] = {
    "OFF", "ROOM", "STUDIO_A", "STUDIO_B", "STUDIO_C", "HALL", "SPACE", "ECHO", "DELAY", "PIPE",
};

TUnk7F01C5A0::TUnk7F01C5A0() : m_oPresets(10, 0), m_iUnk10(PRESET_Off)
{
    AddPresets();
}

TUnk7F01C5A0::~TUnk7F01C5A0()
{
    m_oPresets.FreeData();
}

TBOOL TUnk7F01C5A0::SetReverb(TINT a_iOn, TINT a_iPreset)
{
    m_iUnk10 = a_iPreset;
    return ApplyPreset(a_iOn, a_iPreset);
}
