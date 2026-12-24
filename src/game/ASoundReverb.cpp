// Unit 0x7F01C5A0-0x7F01C6B8: the sound manager's reverb
// (include/game/ASoundReverb.h).
#include <new>
#include "game/ASoundReverb.h"

// The presets' names. Nothing uses them.
const TCHAR *g_aszReverbPresets[] = {
    "OFF", "ROOM", "STUDIO_A", "STUDIO_B", "STUDIO_C", "HALL", "SPACE", "ECHO", "DELAY", "PIPE",
};

ASoundReverb::ASoundReverb() : m_oPresets(10, 0), m_iPreset(PRESET_Off)
{
    AddPresets();
}

ASoundReverb::~ASoundReverb()
{
    m_oPresets.FreeData();
}

TBOOL ASoundReverb::SetReverb(TINT a_iOn, TINT a_iPreset)
{
    m_iPreset = a_iPreset;
    return ApplyPreset(a_iOn, a_iPreset);
}
